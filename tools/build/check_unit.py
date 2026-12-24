#!/usr/bin/env python3
"""Check one link unit against main.dol with the sources as they are now, without a build.

A link unit is one `game A-B ...` line of config/RFEE01/link_select.txt. The check generates the
unit's source from the per-function files, compiles it and places it over the DOL, exactly as
gen_units.py does. Sources changed since the last survey.py run are checked again first.

Nothing the build uses is written: the generated source, the alias header, the survey of the
changed files and the result stay under build/tmp/check_unit/<name>/. Two checks may run at the
same time under different names.

Needs a finished build (`ninja`) and one run of survey.py and tu_analyze.py, as gen_units.py does.

usage:
  check_unit.py <fn_X | ADDR | A-B>               the unit as its line says
        --opts "order hoist"  replace the line's options (tokens as in link_select.txt)
        --data                then list the data the unit still references instead of defining it
        --list                only print the unit's functions and where each comes from
        --asm fn_a,fn_b       link these functions as asm ("--asm -" for none)
        --give fn_a,fn_b      take these functions off the line's asm list
        --auto                let the repair loop of try_units.py choose the options (slow)
        --name NAME           scratch folder name (default: default)
  check_unit.py lib/<repo>/<source>               does this library source place as a whole object?

exit code 0 = the unit places. The last line printed is the link_select.txt line that was checked.
"""
import argparse
import concurrent.futures as cf
import json
import os
import re
import shlex
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
BUILD = os.path.join(ROOT, "tools", "build")
SEL = os.path.join(ROOT, "config", "RFEE01", "link_select.txt")
SURVEY = os.path.join(ROOT, "build", "tmp", "buildtree", "survey.json")
UNITS = os.path.join(ROOT, "build", "tmp", "buildtree", "tu_units.json")
WORK = os.path.join(ROOT, "build", "tmp", "check_unit")


def die(msg):
    print("check_unit:", msg)
    sys.exit(2)


def cached(name, deps, make):
    """A value that only depends on files the build writes, kept across calls."""
    import pickle
    sig = [os.stat(os.path.join(ROOT, d)).st_mtime_ns for d in deps]
    cdir = os.path.join(WORK, "cache")
    path = os.path.join(cdir, name + ".pkl")
    try:
        with open(path, "rb") as f:
            got, obj = pickle.load(f)
        if got == sig:
            return obj
    except Exception:  # noqa: BLE001  (missing, half-written or stale: rebuild)
        pass
    obj = make()
    os.makedirs(cdir, exist_ok=True)
    tmp = f"{path}.{os.getpid()}.tmp"
    with open(tmp, "wb") as f:
        pickle.dump((sig, obj), f, protocol=4)
    os.replace(tmp, path)
    return obj


MODEL_DEPS = ["config/RFEE01/symbols.txt", "config/RFEE01/symbols.base.txt", "config/RFEE01/splits.txt",
              "build/RFEE01/asm", "orig/RFEE01/sys/main.dol", "tools/build/dolmodel.py", "tools/build/gen_tu.py"]


def warm_caches(PL, G=None):
    S = cached("dolmodel", MODEL_DEPS, PL.M.model)
    PL._cache.update(S=S, dol=PL.M.Dol(), by_addr=sorted((s.addr, s.name) for s in S.values()))
    if G is not None:
        G._asm["idx"] = cached("asm_idx", MODEL_DEPS, G._asm_lines)


def sel_lines():
    out = []
    for line in open(SEL, encoding="utf-8"):
        p = line.split("#", 1)[0].split()
        if len(p) >= 2 and p[0] == "game":
            a, b = p[1].split("-")
            out.append((int(a, 16), int(b, 16), p[2:]))
    return out


def resolve(target, units):
    """-> (start, end, tokens of the selection line or None)"""
    lines = sel_lines()
    m = re.fullmatch(r"([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})", target)
    if m:
        s, e = int(m.group(1), 16), int(m.group(2), 16)
        return s, e, next((o for a, b, o in lines if (a, b) == (s, e)), None)
    m = re.fullmatch(r"(?:fn_|0x)?([0-9A-Fa-f]{8})", target)
    if not m:
        die(f"cannot read target {target!r} (fn_X, an address or A-B)")
    addr = int(m.group(1), 16)
    for a, b, o in lines:
        if a <= addr < b:
            return a, b, o
    for u in units:
        if int(u["text"][0], 16) <= addr < int(u["text"][1], 16):
            return int(u["text"][0], 16), int(u["text"][1], 16), None
    die(f"{target}: no unit holds this address")


def group(units, s, e):
    g = [u for u in units if s <= int(u["text"][0], 16) and int(u["text"][1], 16) <= e]
    if not g or int(g[0]["text"][0], 16) != s or int(g[-1]["text"][1], 16) != e:
        die(f"{s:08X}-{e:08X} does not follow the unit map (build/tmp/buildtree/tu_units.json)")
    if len(g) == 1:
        return dict(g[0])
    data = {}
    for x in g:
        for sec, (lo, hi) in (x.get("data") or {}).items():
            if lo != hi:
                data[sec] = [min(data[sec][0], lo), max(data[sec][1], hi)] if sec in data else [lo, hi]
    return {"unit": g[0]["unit"], "units": [x["unit"] for x in g], "text": [g[0]["text"][0], g[-1]["text"][1]],
            "functions": [f for x in g for f in x["functions"]], "data": data}


def shared_path(p):
    import hashlib
    return os.path.join(WORK, "cache", "overlay",
                        hashlib.sha1(p.encode("utf-8")).hexdigest()[:24] + ".json")


def shared_get(p, sig):
    """The check result of file `p` in state `sig`, if any scratch name has made it already."""
    try:
        with open(shared_path(p), encoding="utf-8") as f:
            c = json.load(f)
        if c.get("file") == p and c.get("sig") == sig:
            return c["res"]
    except Exception:  # noqa: BLE001  (missing or half-written: check the file ourselves)
        pass
    return None


def shared_put(p, sig, res):
    """Publish a result, unless the file changed while it was checked (the result is then of an unknown state)."""
    try:
        st = os.stat(os.path.join(ROOT, p))
        if [st.st_mtime_ns, st.st_size] != sig[:2]:
            return
        path = shared_path(p)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        tmp = f"{path}.{os.getpid()}.tmp"
        with open(tmp, "w", encoding="utf-8") as f:
            json.dump({"file": p, "sig": sig, "res": res}, f)
        os.replace(tmp, path)
    except OSError:
        pass


def overlay(names, scratch):
    """survey.json plus a fresh check of every changed file that touches the unit -> private copy"""
    import survey as SV
    sv = json.load(open(SURVEY))
    by = {r["file"]: r for r in sv}
    t0 = os.path.getmtime(SURVEY)
    game = os.path.join(ROOT, "src", "game")
    headers = {}   # basename -> mtime_ns of headers changed since the survey
    cand = []
    for dp, dn, fn in os.walk(game):
        if os.path.basename(dp) == "wip":
            dn[:] = []
            continue
        for f in fn:
            full = os.path.join(dp, f)
            try:
                st = os.stat(full)
            except OSError:   # a temporary file, gone again
                continue
            if f.endswith((".h", ".hpp", ".inc")):
                if st.st_mtime > t0:
                    headers[f] = max(headers.get(f, 0), st.st_mtime_ns)
            elif f.endswith((".c", ".cpp")):
                cand.append((os.path.relpath(full, ROOT).replace(os.sep, "/"), full, st))
    todo = []
    for p, full, st in cand:
        old = by.get(p)
        mine = bool(old and names & set(old.get("funcs") or {}))
        changed = old is None or st.st_mtime > t0
        if not changed and not (mine and headers):
            continue
        try:
            txt = open(full, encoding="utf-8", errors="ignore").read()
        except OSError:
            continue
        hsig = max([t for h, t in headers.items() if h in txt] or [0])
        if not changed and not hsig:
            continue
        if not mine and not names & set(re.findall(r"fn_[0-9A-F]{8}", txt)):
            continue
        try:   # the symbol map changes the check's result too
            smt = os.stat(os.path.splitext(full)[0] + ".symbols.json").st_mtime_ns
        except OSError:
            smt = 0
        todo.append((p, [st.st_mtime_ns, st.st_size, hsig, smt]))
    cpath = os.path.join(scratch, "overlay.json")
    cache = json.load(open(cpath)) if os.path.exists(cpath) else {}
    SV.OBJ_DIR = os.path.join(scratch, "obj")
    os.makedirs(SV.OBJ_DIR, exist_ok=True)
    # A result depends on the file's state only, so every scratch name shares it.
    fresh = []
    for p, sig in todo:
        if cache.get(p, {}).get("sig") == sig:
            continue
        r = shared_get(p, sig)
        if r is None:
            fresh.append(p)
        else:
            cache[p] = {"sig": sig, "res": r}
    if fresh:
        sigs = dict(todo)
        with cf.ThreadPoolExecutor(3) as ex:
            for p, r in zip(fresh, ex.map(SV.one, fresh)):
                cache[p] = {"sig": sigs[p], "res": r}
                shared_put(p, sigs[p], r)
    cache = {p: cache[p] for p, _ in todo}
    json.dump(cache, open(cpath, "w"), indent=0)
    if not cache:   # nothing of this unit changed since the survey: no private copy needed
        return SURVEY, [], []
    for p, c in cache.items():
        by[p] = c["res"]
    out = os.path.join(scratch, "survey.json")
    json.dump(sorted(by.values(), key=lambda r: r["file"]), open(out, "w"), indent=0)
    return out, sorted(cache), fresh


SMALL = (".bss", ".sbss", ".sdata", ".sbss2")
NODATA = (".text", ".init", "extab", "extabindex", ".ctors", ".dtors")


def data_view(u, names, r, S):
    """Data labels the unit should define and its object does not own: those inside the ranges the
    unit map gives it (.rodata/.data/.sdata2), and variables (.bss/.sbss/.sdata) its functions use."""
    owned = {sec: (int(a, 16), int(b, 16)) for sec, (a, b) in (r.get("ranges") or {}).items()}
    mapped = {}
    for sec, (lo, hi) in (u.get("data") or {}).items():
        if sec not in SMALL and int(lo, 16) < int(hi, 16):
            mapped[sec] = (int(lo, 16), int(hi, 16))
    rows, tot = [], {}
    for o in S.values():
        if o.type == "function" or not o.sec or o.sec in NODATA:
            continue
        rng = owned.get(o.sec)
        if rng and rng[0] <= o.addr < rng[1]:
            continue
        users = set(o.refby)
        mine = users & names
        inmap = o.sec in mapped and mapped[o.sec][0] <= o.addr < mapped[o.sec][1]
        if inmap:
            kind = "in range"
        elif mine and users <= names:
            kind = "only this unit"
        elif mine:
            kind = "shared"
        else:
            continue
        rows.append((o.sec, o.addr, o.name, o.size, kind, sorted(mine), len(users - names)))
        tot[(o.sec, kind)] = tot.get((o.sec, kind), 0) + o.size
    print("data not defined by this unit (in range = inside the unit map's range; only this unit = a variable "
          "no other unit uses; shared = other units use it too, one of them must define it):")
    for (sec, kind), n in sorted(tot.items()):
        print(f"  {sec:8} {kind:14} {n:7} bytes")
    for sec, addr, name, size, kind, mine, others in sorted(rows)[:120]:
        print(f"  {sec:8} {name:28} 0x{size:<5X} {kind:14} "
              + (",".join(mine[:4]) + (" ..." if len(mine) > 4 else "")) + (f"  (+{others} functions of other units)" if others else ""))
    if len(rows) > 120:
        print(f"  ... {len(rows) - 120} more")
    if not rows:
        print("  none")


def lib_main(key):
    """One library source, placed the way the build does (names by address)."""
    t_start = time.time()
    sys.path.insert(0, BUILD)
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import place as PL
    import try_units as T
    warm_caches(PL)
    key = key.replace(os.sep, "/")
    key = key[4:] if key.startswith("lib/") else key
    manifest = json.load(open(os.path.join(ROOT, "lib", "manifest.json")))
    lib_map = json.load(open(os.path.join(ROOT, "lib", "map.json")))
    if key not in manifest or key not in lib_map["sources"]:
        die(f"{key}: not in lib/manifest.json or lib/map.json (no recorded flags or no mapped functions)")
    T.warm_up(dict(asm=False, lit=True, shrink=False, v2=True, prev=SEL))
    r = T._lib_one(key)
    st = lib_map["sources"][key]["functions"]
    bad = sorted(f for f, x in st.items() if x[2] != "ok")
    print(f"lib {key}: {'PLACES' if r['ok'] else 'FAIL'} ({r['cls']}), {len(st)} mapped functions"
          + (f", {len(bad)} not ok in lib/map.json: {','.join(bad[:6])}" if bad else "") + f", {time.time() - t_start:.0f} s")
    for err in (r.get("errors") or [])[:8]:
        print("  error:", str(err).replace("\n", " ")[:300])
    if r["ok"]:
        print("  ranges:", " ".join(f"{k}:{a}-{b}" for k, (a, b) in r.get("ranges", {}).items()))
        print(f"lib {key}")
    sys.exit(0 if r["ok"] else 1)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("target")
    ap.add_argument("--name", default="default", help="scratch folder name under build/tmp/check_unit/")
    ap.add_argument("--give")
    ap.add_argument("--asm")
    ap.add_argument("--opts")
    ap.add_argument("--auto", action="store_true")
    ap.add_argument("--no-shrink", action="store_true", help="with --auto: skip the pass that gives asm functions back")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--data", action="store_true")
    a = ap.parse_args()
    if not re.fullmatch(r"[A-Za-z0-9_.\-]+(/[A-Za-z0-9_.\-]+)*", a.name):
        die("--name: letters, digits, _ . - and / only")
    if a.target.replace(os.sep, "/").startswith("lib/") or a.target.endswith((".c", ".cpp", ".cp")):
        lib_main(a.target)
    t_start = time.time()
    scratch = os.path.join(WORK, *a.name.split("/"))
    inc = os.path.join(scratch, "inc")
    os.makedirs(inc, exist_ok=True)

    units = json.load(open(UNITS))
    s, e, tokens = resolve(a.target, units)
    u = group(units, s, e)
    names = set(u["functions"])

    sys.path.insert(0, BUILD)
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import gen_tu as G
    import place as PL
    import try_units as T
    import gen_units as GU
    import check_func as CF

    warm_caches(PL, G)
    G.SURVEY, changed, fresh = overlay(names, scratch)
    T.TU_DIR = os.path.join(scratch, "tu")
    os.makedirs(T.TU_DIR, exist_ok=True)
    GU.ALIASES = os.path.join(inc, "check_unit_aliases.h")
    T.warm_up(dict(asm=True, lit=True, shrink=not a.no_shrink, v2=True, prev=SEL))
    GU.write_aliases(T.RENAMES)
    ok_files = T._WORK["ok_files"]

    S = G._dol()[1]
    key = tuple(u["text"])
    prev = T.PREV.get(key)
    line_asm = list(prev[0]) if prev else []
    opts = set(prev[1]) if prev else set()
    print(f"unit {key[0]}-{key[1]}: {len(u['functions'])} functions, "
          + (f"linked from C with {len(line_asm)} asm" if prev else "not linked from C yet")
          + (f"; fresh check of {len(changed)} changed files" if changed else ""))
    missing = [f for f in u["functions"] if f not in ok_files]
    if a.list:
        for f in u["functions"]:
            how = "no exact C" if f in missing else ("asm" if f in line_asm else "C")
            print(f"  {f}  0x{S[f].size:04X}  {how:10}  {ok_files[f][0] if f in ok_files else ''}")
        return

    inc_rel = os.path.relpath(inc, ROOT)
    orig_compile = PL.compile_src

    def compile_src(src, cc="GC/3.0a5.2", flags=CF.DEFAULT_FLAGS, out=None):
        p = os.path.join(ROOT, src)
        txt = open(p).read()
        if '#include "tu/lib_aliases.h"' in txt:
            open(p, "w").write(txt.replace('#include "tu/lib_aliases.h"', '#include "check_unit_aliases.h"'))
        fl = (shlex.split(flags) if isinstance(flags, str) else list(flags)) + ["-i", inc_rel]
        return orig_compile(src, cc, fl, out)
    PL.compile_src = compile_src

    # place.py resolves a referenced name the DOL does not know by the address it lands on; the
    # real link cannot (C++ linkage on a fn_ name, a class that is local to one file but whose
    # vtable or method another unit defines). Code of a unit function using such a name is an error.
    orig_place = PL.place_game

    unit_files = {ok_files[f][0] for f in names if f in ok_files}
    side = {}

    def other_namers():
        """label -> source files outside the unit whose symbol map names it and that link from C"""
        if "m" not in side:
            import glob
            asm_listed = {f for _s, _e, o in sel_lines() for x in o if x.startswith("asm=") for f in x[4:].split(",")}
            okf = {}
            for r in json.load(open(G.SURVEY)):
                okf[r["file"]] = [f for f, st in (r.get("funcs") or {}).items() if st == "OK"]
            m = {}
            for jp in glob.glob(os.path.join(ROOT, "src", "game", "**", "*.symbols.json"), recursive=True):
                if os.sep + "wip" + os.sep in jp:
                    continue
                stem = os.path.relpath(jp, ROOT).replace(os.sep, "/")[:-len(".symbols.json")]
                src = next((stem + x for x in (".cpp", ".c") if os.path.exists(os.path.join(ROOT, stem + x))), None)
                if src is None or src in unit_files or not [f for f in okf.get(src, ()) if f not in asm_listed]:
                    continue
                try:
                    mp = json.load(open(jp))
                except ValueError:
                    continue
                for label in mp.values():
                    if isinstance(label, str):
                        m.setdefault(label, set()).add(src)
            side["m"] = m
        return side["m"]

    def place_game(obj, known):
        P, dropped = orig_place(obj, known)
        secs, syms, relocs = PL.parse_elf(obj)
        # names local to one file of the unit (namespace tu_fN) that the object only references
        local, orphan = {}, set()
        for s in syms:
            if s["shndx"] == 0 and re.search(r"tu_f\d+", s["name"]):
                if s["name"] in known:
                    local.setdefault(known[s["name"]], set()).add(s["name"])
                else:
                    orphan.add(s["name"])
        clash = {}
        for label, ns in local.items():
            others = sorted(other_namers().get(label, ()))
            if len(ns) > 1 or others:
                for n in ns:
                    clash[n] = (label, f"{len(ns)} files of the unit name it" if len(ns) > 1 else f"{others[0]} names it too")
        if P.ext_resolved or clash or orphan:
            users = {}
            for si, lst in relocs.items():
                funcs = sorted((s["value"], s["value"] + s["size"], s["name"]) for s in syms
                               if s["shndx"] == si and s["type"] == 2 and s["size"])
                for rel in lst:
                    off, tname = rel[0], rel[2]
                    if tname in P.ext_resolved or tname in clash or tname in orphan:
                        f = next((n for x, y, n in funcs if x <= off < y), None)
                        f = known.get(f, f)
                        if f in names:
                            users.setdefault(tname, set()).add(f)
            for tname, fs in sorted(users.items()):
                if tname in clash:
                    label, why = clash[tname]
                    P.errors.insert(0, f"symbol map label {label} is also referenced as {tname}, which the link does not "
                                       f"define (from {','.join(sorted(fs))}): one DOL label takes one name and {why}; "
                                       f"the class needs one definition shared by those files (a header)")
                elif tname in orphan:
                    P.errors.insert(0, f"symbol map label ? is also referenced as {tname}, which the link does not define "
                                       f"(from {','.join(sorted(fs))}): the name is local to one file of the unit (namespace "
                                       f"tu_fN) and nothing defines it; a class whose vtable or methods are in the DOL needs "
                                       f"one definition shared by its files (a header)")
                else:
                    P.errors.insert(0, f"symbol map label {P.ext_resolved[tname]} is also referenced as {tname}, which the "
                                       f"link does not define (from {','.join(sorted(fs))}): no object defines that name")
        return P, dropped
    PL.place_game = place_game

    last = {}
    orig_once = T.run_once

    def once(*args, **kw):
        r = orig_once(*args, **kw)
        last["r"] = r
        return r
    T.run_once = once

    if a.auto:
        r = T.run(u, ok_files)
    else:
        asm = line_asm
        if a.asm is not None:
            asm = [f for f in a.asm.split(",") if f and f != "-"]
        if a.give:
            give = set(a.give.split(","))
            stray = sorted(give - set(asm))
            if stray:
                print("  note: not on the asm list:", ",".join(stray))
            asm = [f for f in asm if f not in give]
        if a.opts is not None:
            opts = set(a.opts.split())
        bad = sorted(set(asm) - names)
        if bad:
            die("not in this unit: " + ",".join(bad))
        T.PREV[key] = (asm, opts)
        r = T.prev_result(u, ok_files) or last.get("r")

    json.dump(r, open(os.path.join(scratch, "last.json"), "w"), indent=1)
    asm_now = r.get("asm") or []
    print(f"result: {'PLACES' if r['ok'] else 'FAIL'} ({r.get('cls')}), "
          f"{len(u['functions']) - len(asm_now)} of {len(u['functions'])} functions from C, "
          f"{len(asm_now)} asm (0x{r.get('asm_bytes', 0):X} bytes), {time.time() - t_start:.0f} s")
    if missing:
        print(f"  no exact C ({len(missing)}): " + ",".join(missing[:12]) + (" ..." if len(missing) > 12 else ""))
    if asm_now:
        print("  asm: " + ",".join(asm_now[:40]) + (" ..." if len(asm_now) > 40 else ""))
    if a.auto and r.get("why"):
        for f, w in list(r["why"].items())[:40]:
            print(f"  why {f}: {str(w)[:150]}")
    if not r["ok"]:
        for err in (r.get("errors") or [])[:8]:
            print("  error:", str(err).replace("\n", " ")[:300])
        if r.get("compile_out"):
            print("  compiler:", r["compile_out"][:1500])
    if r.get("source"):
        print("  source:", r["source"].replace(os.sep, "/"))
    if r["ok"]:
        tmp = os.path.join(scratch, "line.txt")
        import contextlib
        import io
        with contextlib.redirect_stdout(io.StringIO()):
            T.write_select([r], [], path=tmp)
        print(next(l for l in open(tmp).read().split("\n") if l.startswith("game ")))
    if a.data:
        data_view(u, names, r, PL._cache["S"])   # the model with references (G._dol()'s has none)
    sys.exit(0 if r["ok"] else 1)


if __name__ == "__main__":
    main()
