#!/usr/bin/env python3
"""Give the data symbols of symbols.base.txt the size the compiled sources give them.

The progress report (objdiff) compares a data section symbol by symbol. A symbol whose size
includes the padding behind the object, or one symbol for several objects, makes it skip the whole
section, although the section links from C and main.dol matches. This takes the borders and sizes
from the objects of the units that link from C, for every section the report does not count:

- a symbol with another size gets the size of the compiled object;
- an object without a symbol gets one (lbl_<address>);
- a label inside an object goes, unless a source or a tool names it (then the section is left
  alone).

A section is left alone too when its object does not line up with the original: longer than its
range (the link strips its tail), an lbl_ object at another address, or other bytes.

usage (after a finished build with `ninja`):
  python3 -I tools/build/exact_sizes.py            only report
  python3 -I tools/build/exact_sizes.py --write    write symbols.base.txt and drop the entries of
                                                   units.json (symbol_sizes) that it replaces
Then run gen_config.py, configure.py and ninja.
"""
import argparse
import bisect
import collections
import json
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CFG = os.path.join(ROOT, "config", "RFEE01")
BASE = os.path.join(CFG, "symbols.base.txt")
UNITS = os.path.join(CFG, "units.json")
SECTIONS = (".bss", ".data", ".rodata", ".sdata", ".sdata2", ".sbss", ".sbss2")
SYMBOL = re.compile(r"^(\S+) = (\.\w+|extab\w*):0x([0-9A-F]+); // (.*)$")


def parse_elf(path):
    """-> section index -> [(offset, size, name)], section index -> (name, size, bytes)"""
    b = open(path, "rb").read()
    shoff, = struct.unpack(">I", b[32:36])
    n, strndx = struct.unpack(">HH", b[48:52])
    heads = [struct.unpack(">10I", b[shoff + i * 40:shoff + i * 40 + 40]) for i in range(n)]

    def text(tab, off):
        return b[tab[4] + off:b.index(b"\0", tab[4] + off)].decode("latin1")
    syms, secs = collections.defaultdict(list), {}
    for i, h in enumerate(heads):
        if h[1] in (1, 8):
            secs[i] = (text(heads[strndx], h[0]), h[5], b[h[4]:h[4] + h[5]] if h[1] == 1 else b"")
        elif h[1] == 2:
            tab = heads[h[6]]
            for k in range(h[5] // 16):
                name, val, size, info, _, sec = struct.unpack(">IIIBBH", b[h[4] + k * 16:h[4] + k * 16 + 16])
                if 0 < sec < n and info & 15 in (0, 1) and size:
                    syms[sec].append((val, size, text(tab, name)))
    return syms, secs


def named_labels():
    """The lbl_ names that sources, library lists, tools or the config use (drafts do not count)."""
    out, rx = set(), re.compile(rb"lbl_[0-9A-F]{8}")
    files = subprocess.run(["git", "ls-files", "-z", "src/game", "lib", "tools"], cwd=ROOT, capture_output=True, check=True)
    names = [f for f in files.stdout.decode("utf-8").split("\0")
             if f.endswith((".c", ".cpp", ".h", ".hpp", ".inc", ".json", ".py")) and "/wip/" not in f and "/equiv/" not in f]
    for f in names + ["config/RFEE01/config.yml", "config/RFEE01/link_select.txt"]:
        p = os.path.join(ROOT, f)
        if os.path.isfile(p):
            out |= {m.decode() for m in rx.findall(open(p, "rb").read())}
    return out


def mismatch(objs, sec, target, start, end):
    """Why the compiled section does not line up with the original, or None."""
    if objs[-1][0] + objs[-1][1] > end - start:
        return "longer than its range"
    if any(re.fullmatch(r"lbl_[0-9A-F]{8}", n) and int(n[4:], 16) != start + v for v, _, n in objs):
        return "a named object lies elsewhere"
    if any(p[0] + p[1] > q[0] for p, q in zip(objs, objs[1:])):
        return "overlapping objects"
    m = min(len(sec[2]), len(target[2]))
    if sec[2][:m] != target[2][:m] or any(target[2][m:]):
        return "other bytes before relocation"
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    report = json.load(open(os.path.join(ROOT, "build", "RFEE01", "report.json")))
    objdiff = {u["name"]: u for u in json.load(open(os.path.join(ROOT, "objdiff.json")))["units"]}
    data = json.load(open(UNITS))
    units = {"main/" + os.path.splitext(u["name"])[0]: u for u in data["units"]}
    lines = open(BASE, encoding="utf-8", newline="").read().split("\n")
    at, starts = {}, collections.defaultdict(list)     # (section, address) -> [(line, name, size)]
    for i, line in enumerate(lines):
        m = SYMBOL.match(line)
        if m:
            z = re.search(r"size:0x([0-9A-F]+)", m[4])
            at.setdefault((m[2], int(m[3], 16)), []).append((i, m[1], int(z[1], 16) if z else None))
    for sec, addr in at:
        starts[sec].append(addr)
    for lst in starts.values():
        lst.sort()
    named = named_labels()
    resize, add, drop, left, handled = {}, {}, set(), collections.Counter(), 0
    for u in report["units"]:
        unit, od = units.get(u["name"]), objdiff.get(u["name"])
        todo = [s for s in u.get("sections", []) if s["name"] in SECTIONS and s.get("fuzzy_match_percent", 0) < 100]
        if not todo or not unit or not od or not u["metadata"].get("complete") \
                or not os.path.exists(os.path.join(ROOT, od["base_path"])):
            continue
        osyms, osecs = parse_elf(os.path.join(ROOT, od["base_path"]))
        _, tsecs = parse_elf(os.path.join(ROOT, od["target_path"]))
        for s in todo:
            sec, size = s["name"], int(s["size"])
            oi = [i for i in osecs if osecs[i][0] == sec and osecs[i][1]]
            ti = [i for i in tsecs if tsecs[i][0] == sec]
            if len(oi) != 1 or len(ti) != 1 or sec not in unit["ranges"]:
                left["no single section"] += size
                continue
            start, end = (int(v, 16) for v in unit["ranges"][sec])
            objs = sorted(o for o in osyms[oi[0]] if not o[2].startswith("..."))
            why = mismatch(objs, osecs[oi[0]], tsecs[ti[0]], start, end) if objs else "no symbols"
            offsets = {o[0] for o in objs}
            inside = [x for x in starts[sec][bisect.bisect_left(starts[sec], start):bisect.bisect_left(starts[sec], end)]
                      if x - start not in offsets]
            if not why and any(n in named for x in inside for _, n, _ in at[(sec, x)]):
                why = "a source or a tool names a label inside an object"
            if why:
                left[why] += size
                continue
            handled += size
            drop |= {i for x in inside for i, _, _ in at[(sec, x)]}
            for off, z, _ in objs:
                old = at.get((sec, start + off))
                if not old:
                    add[(sec, start + off)] = z
                for i, name, was in old or ():
                    if was != z:
                        resize[i] = (name, z)
    print(f"{handled} bytes in sections that get exact symbols: {len(resize)} sizes, {len(add)} new symbols, "
          f"{len(drop)} labels inside an object")
    for why, size in left.most_common():
        print(f"  left alone, {why}: {size} bytes")
    if not a.write:
        return
    for i, (_, z) in resize.items():
        lines[i] = re.sub(r"size:0x[0-9A-F]+", f"size:0x{z:X}", lines[i], count=1)
    behind = collections.defaultdict(list)             # line -> new symbols that follow it
    for (sec, addr), z in add.items():
        prev = starts[sec][bisect.bisect_left(starts[sec], addr) - 1]
        behind[max(i for i, _, _ in at[(sec, prev)])].append((addr, f"lbl_{addr:08X} = {sec}:0x{addr:08X}; // type:object size:0x{z:X}"))
    out = []
    for i, line in enumerate(lines):
        if i not in drop:
            out.append(line)
        out += [t for _, t in sorted(behind.get(i, ()))]
    open(BASE, "w", encoding="utf-8", newline="").write("\n".join(out))
    changed, n = {name for name, _ in resize.values()}, 0
    for u in data["units"]:
        for name in [x for x in u.get("symbol_sizes", {}) if x in changed]:
            del u["symbol_sizes"][name]
            n += 1
        if "symbol_sizes" in u and not u["symbol_sizes"]:
            del u["symbol_sizes"]
    if n:
        open(UNITS, "w", encoding="utf-8", newline="\n").write(json.dumps(data, indent=1))
    print("written: symbols.base.txt" + (f", {n} symbol_sizes entries dropped from units.json" if n else ""))


if __name__ == "__main__":
    sys.exit(main())
