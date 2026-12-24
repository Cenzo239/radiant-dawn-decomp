#!/usr/bin/env python3
"""Does every function of the game code still have an exact source?

Lists the functions of symbols.txt below the library range that no file under src/game/ defines
exactly, by the last survey.py run (build/tmp/buildtree/survey.json). Drafts under wip/ and equiv/
do not count. Run it after survey.py when functions moved between files or files were removed: a
build alone does not notice a lost source as long as src/tu/ still holds the generated copy.

usage: python3 -I tools/build/check_cover.py        exit code 1 = a function has no source
"""
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SURVEY = os.path.join(ROOT, "build", "tmp", "buildtree", "survey.json")
SYMBOLS = os.path.join(ROOT, "config", "RFEE01", "symbols.base.txt")
LIB_START = 0x8028BC54     # first library function (docs/LIB.md), as in gen_units.py


def main():
    if not os.path.exists(SURVEY):
        sys.exit("no survey.json: run tools/build/survey.py first")
    exact, stale = set(), []
    for r in json.load(open(SURVEY, encoding="utf-8")):
        if "/wip/" in r["file"] or "/equiv/" in r["file"]:
            continue
        if not os.path.exists(os.path.join(ROOT, r["file"])):
            stale.append(r["file"])
            continue
        exact |= {f for f, state in (r.get("funcs") or {}).items() if state == "OK"}
    lost, n = [], 0
    for line in open(SYMBOLS, encoding="utf-8"):
        m = re.match(r"(\S+) = \.text:0x([0-9A-F]{8}); // type:function size:0x([0-9A-F]+)", line)
        if m and int(m[2], 16) < LIB_START and not m[1].startswith("@"):
            n += 1
            if m[1] not in exact:
                lost.append((m[1], int(m[3], 16)))
    if stale:
        print(f"{len(stale)} files of the survey are gone (run survey.py again for a sure answer): {', '.join(stale[:5])}")
    for name, size in lost:
        print(f"  no exact source: {name} (0x{size:X})")
    print(f"{n - len(lost)} of {n} functions have an exact source")
    return 1 if lost else 0


if __name__ == "__main__":
    sys.exit(main())
