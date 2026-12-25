# Fire Emblem: Radiant Dawn decompilation

[![Code](https://bytematch.dev/Cenzo239/radiant-dawn-decomp.svg?label=Code&measure=matched_code_percent)](https://bytematch.dev/Cenzo239/radiant-dawn-decomp)
[![Functions](https://bytematch.dev/Cenzo239/radiant-dawn-decomp.svg?label=Functions&measure=matched_functions)](https://bytematch.dev/Cenzo239/radiant-dawn-decomp)

A matching decompilation of *Fire Emblem: Radiant Dawn* for the Wii (US release, Rev 1, game ID
`RFEE01`). The build reproduces the original `main.dol` byte for byte (SHA-1
`d1b8deabfec5a96bf38945665ffe203867612c1c`).

Want to play it on a computer? [fe10dc-port](https://github.com/Cenzo239/fe10dc-port) is the native
port for macOS, Linux and Windows, built from this decompilation.

## Status

- **All 12,787 functions match**, 100 % of the code bytes. A small part of them is assembly, mostly
  low-level SDK code.
- **About 96 % of the data** matches from C. The build takes what is not defined in C from your own
  `main.dol`.

## No game files

This repository contains no disc image, no `main.dol` and no game assets: no graphics, fonts, music,
videos or story text. The source does contain the tables and internal strings that are compiled into
`main.dol`, such as IDs, file names and debug messages, and a small amount of assembly. You need your
own legally obtained copy of the game. A guard (`tools/guard/`) checks every push and pull request for
game files.

## Building

You need Python 3 and [ninja](https://ninja-build.org/) ([details](docs/dependencies.md)).

1. Extract your copy in Dolphin (*Properties*, *Filesystem*, right-click *Data Partition*, *Extract
   Entire Partition*) to `orig/RFEE01/` so that `orig/RFEE01/sys/main.dol` exists.
2. Build. The first run downloads the compilers and tools:

   ```sh
   python3 configure.py
   ninja
   ```

The build ends with `main.dol: OK`.

## Contributing

Help is welcome, including work done with AI agents. Start with [CONTRIBUTING.md](CONTRIBUTING.md)
(setup, compiler, where code goes) and [docs/MATCHING.md](docs/MATCHING.md) (what we know about the
compiler).

## Layout

- `src/game/`: game code, grouped by address region
- `src/tu/`: source files the build links, generated from `src/game/` (don't edit them by hand)
- `lib/`: SDK and library code, by origin (see Credits)
- `config/RFEE01/`: symbols, splits and unit lists
- `docs/`: [build pipeline](docs/BUILD.md), [matching notes](docs/MATCHING.md),
  [library code](docs/LIB.md), [file formats](docs/FORMATS.md) and more
- `wip/` and `equiv/` folders: old drafts and equivalent versions that don't match

## Credits

- [decomp-toolkit](https://github.com/encounter/decomp-toolkit),
  [dtk-template](https://github.com/encounter/dtk-template) and
  [objdiff](https://github.com/encounter/objdiff) by encounter and contributors
- [popzol](https://github.com/popzol) for matching hundreds of functions and much of the linking and
  data work, and [MisterPxl](https://github.com/MisterPxl) for more matched functions
- An anonymous donor for the library code in `lib/donor/` and help with the last open functions
- [doldecomp/ogws](https://github.com/doldecomp/ogws),
  [koopthekoopa/wii-ipl](https://github.com/koopthekoopa/wii-ipl),
  [SMGCommunity/Petari](https://github.com/SMGCommunity/Petari),
  [xbret/xenoblade](https://github.com/xbret/xenoblade),
  [Nikman800/wiiplay-pc](https://github.com/Nikman800/wiiplay-pc),
  [TeamOrre/xd-decomp](https://github.com/TeamOrre/xd-decomp) and
  [InusualZ/mhtri-decomp](https://github.com/InusualZ/mhtri-decomp) for the other library sources in
  `lib/`
- Much of the work was done with AI coding agents and checked by byte comparison.

## License

The project's own code is released under [CC0 1.0](LICENSE). Files under `lib/` keep the license of
the project they come from. This project is not affiliated with, endorsed or sponsored by Nintendo or
Intelligent Systems. *Fire Emblem* is a trademark of Nintendo.
