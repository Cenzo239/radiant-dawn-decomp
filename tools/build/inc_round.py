#!/usr/bin/env python3
"""Incremental build round: re-place only the link units whose per-function files changed.

A full round (survey.py, tu_analyze.py, try_units.py --write-select, gen_units.py, gen_config.py,
ninja) re-tries all ~2,200 game units and takes 1-1.5 h. After a matching round usually only a
few dozen units are affected. This script:

  1. finds the src/game files changed since the last good round (git diff against --base, plus
     untracked files; a changed src/game header adds every file that includes it); if anything
     changed that can affect other units globally (tools/build, lib/, config/RFEE01/*.base.txt,
     lib_exclude.txt, configure.py), it stops and asks for a full round (exit code 2);
  2. re-surveys only those files (survey.py merges into survey.json; deleted files are dropped);
  3. runs tu_analyze.py (seconds) and try_units for the units that hold functions of the changed
     files, widened to every unit covered by an existing link_select.txt line that overlaps them
     (file closures, lead merges);
  4. replaces exactly those game lines in config/RFEE01/link_select.txt (library lines and all
     other game lines are kept) and merges the results into try_units.json.

Then run the usual hand fixes and build (gen_units.py, gen_config.py, configure.py, ninja) and
keep the result only with `main.dol: OK`, as after a full round.

Usage: python3 -I tools/build/inc_round.py --base <last good commit> [-j 10] [--dry-run]
"""
import argparse
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import lfopen  # noqa: E402,F401
SEL = os.path.join(ROOT, "config/RFEE01/link_select.txt")
SURVEY = os.path.join(ROOT, "build/tmp/buildtree/survey.json")
UNITS = os.path.join(ROOT, "build/tmp/buildtree/tu_units.json")
TRY = os.path.join(ROOT, "build/tmp/buildtree/try_units.json")

FULL_PREFIXES = ("tools/build/", "lib/", "config/RFEE01/symbols.base.txt", "config/RFEE01/splits.base.txt",
                 "config/RFEE01/lib_exclude.txt", "configure.py")


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, check=True).stdout


def changed_files(base):
    names = set(git("diff", "--name-only", base, "--").split())
    names |= set(git("ls-files", "--others", "--exclude-standard", "src/game").split())
    return sorted(names)


def is_survey_file(p):
    return p.startswith("src/game/") and "/wip" not in p and p.endswith((".c", ".cpp"))


def rng(line):
    a, b = line.split()[1].split("-")
    return int(a, 16), int(b, 16)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--base", required=True, help="commit of the last round that built main.dol: OK")
    ap.add_argument("-j", type=int, default=10)
    ap.add_argument("--dry-run", action="store_true", help="only list the files and units")
    a = ap.parse_args()

    files = changed_files(a.base)
    full = [f for f in files if f.startswith(FULL_PREFIXES)]
    if full:
        print("full round needed, these changed:", *full[:20], sep="\n  ")
        sys.exit(2)
    src = set(f for f in files if is_survey_file(f))
    # a changed src/game header: every per-function file that includes it counts as changed
    headers = [f for f in files if f.startswith("src/game/") and f.endswith((".h", ".hpp", ".inc"))]
    if headers:
        names = [os.path.basename(h) for h in headers]
        for dp, dn, fn in os.walk(os.path.join(ROOT, "src/game")):
            for f in fn:
                path = os.path.relpath(os.path.join(dp, f), ROOT)
                if not is_survey_file(path):
                    continue
                txt = open(os.path.join(ROOT, path), errors="ignore").read()
                if any(n in txt for n in names):
                    src.add(path)
        print(f"{len(headers)} changed headers:", *headers)
    src = sorted(src)
    if not src:
        print("no per-function files changed")
        return
    present = [f for f in src if os.path.exists(os.path.join(ROOT, f))]
    gone = [f for f in src if f not in present]

    # functions of the changed files, before and after
    survey = json.load(open(SURVEY))
    funcs = set()
    for r in survey:
        if r["file"] in src:
            funcs |= set((r.get("funcs") or {}).keys())
    print(f"{len(present)} changed files, {len(gone)} deleted")
    if a.dry_run:
        print(*src, sep="\n  ")
    else:
        if gone:
            survey = [r for r in survey if r["file"] not in gone]
            json.dump(survey, open(SURVEY, "w"), indent=0)
        if present:
            subprocess.run([sys.executable, "-I", os.path.join(HERE, "survey.py"), "-j", str(a.j), *present], cwd=ROOT, check=True)
        subprocess.run([sys.executable, "-I", os.path.join(HERE, "tu_analyze.py")], cwd=ROOT, check=True,
                       stdout=subprocess.DEVNULL)
    for r in json.load(open(SURVEY)):
        if r["file"] in src:
            funcs |= set((r.get("funcs") or {}).keys())
    funcs = {f for f in funcs if f.startswith("fn_")}

    units = json.load(open(UNITS))
    hit = [u for u in units if funcs & set(u["functions"])]
    ranges = [(int(u["text"][0], 16), int(u["text"][1], 16)) for u in hit]
    sel = open(SEL).read().split("\n")
    # widen to the existing selection lines that overlap (closures, lead merges), to a fixpoint
    while True:
        wider = list(ranges)
        for l in sel:
            if l.startswith("game "):
                s, e = rng(l)
                if any(s < b and a_ < e for a_, b in wider):
                    wider.append((s, e))
        lo = sorted(set(wider))
        merged = []
        for s, e in lo:
            if merged and s <= merged[-1][1]:
                merged[-1] = (merged[-1][0], max(merged[-1][1], e))
            else:
                merged.append((s, e))
        if merged == ranges:
            break
        ranges = merged
    ids = [u["unit"] for u in units
           if any(s <= int(u["text"][0], 16) and int(u["text"][1], 16) <= e for s, e in ranges)]
    print(f"{len(funcs)} functions, {len(ids)} units in {len(ranges)} ranges:",
          ", ".join(f"{s:08X}-{e:08X}" for s, e in ranges))
    if a.dry_run:
        return

    sys.path.insert(0, HERE)
    import try_units as T
    captured = []
    orig = T.lead_merges

    def cap(*args, **kw):
        res = orig(*args, **kw)
        captured[:] = res
        return res
    T.lead_merges = cap
    sys.argv = ["try_units.py", "-j", str(a.j), "--asm", "--units", ",".join(map(str, ids))]
    T.main()

    tmp = os.path.join(ROOT, "build/tmp/inc_select.txt")
    T.write_select(captured, [], path=tmp)
    new_lines = [l for l in open(tmp).read().split("\n") if l.startswith("game ")]
    keep = [l for l in sel if not (l.startswith("game ") and any(s <= rng(l)[0] and rng(l)[1] <= e for s, e in ranges))]
    out, done = [], False
    for l in keep:
        if l.startswith("game ") and not done and rng(l)[0] > ranges[0][0]:
            out += new_lines
            done = True
        out.append(l)
    if not done:
        out += new_lines
    # keep game lines in address order (gen_units does not need it, but diffs stay readable)
    head = [l for l in out if not l.startswith("game ")]
    games = sorted((l for l in out if l.startswith("game ")), key=lambda l: rng(l)[0])
    open(SEL, "w").write("\n".join([l for l in head if l] + games) + "\n")
    print(f"link_select.txt: replaced {len(sel) - len(keep)} game lines by {len(new_lines)}")

    if os.path.exists(TRY):
        old = json.load(open(TRY))
        old = [r for r in old if not any(s <= int(r["text"][0], 16) and int(r["text"][1], 16) <= e for s, e in ranges)]
        json.dump(sorted(old + captured, key=lambda r: r["text"][0]), open(TRY, "w"), indent=0)


if __name__ == "__main__":
    main()
