# Tak 2: The Staff of Dreams, decompiled

C++ source for the GameCube game *Tak 2: The Staff of Dreams* (USA, game ID **G2FE78**). The compiler of the original, SN Systems ProDG 3.9.3 (GCC 2.95),
turns it back into the same machine code: the build ends with a `main.dol` that is byte-identical to the one on the disc.

**No game data is included.** You need your own copy of the game to build it.

## State

Complete: every function has source, and `main.dol` has the SHA-1 `ef623a8ce7bbc1e320bacae8ea62be4664ec92c6`, which every build checks.

| Code | Source | Files |
|---|---|---:|
| The game, 0x800034A0–0x80188030 and 0x801AADF0–0x8030B950 (9,178 functions) | `src/game/`: 35 units, and their parts in 20 folders by subject | 597 |
| zlib 1.1.4, included in the unit `resources` | `src/zlib/` | 13 |
| Nintendo's Dolphin SDK | `src/dolphin/`, `src/Runtime/` | 103 |
| C library and maths (newlib 1.8.2), GCC support library | `src/libc/`, `src/libm/`, `src/libgcc/` | 97 |
| SN Systems' runtime | `src/libsn/` | 12 |
| Bink video | `src/bink/` | 16 |
| XML reader | `src/xml/` | 1 |

The game was compiled from 35 large source files. Each is rebuilt as one object, `src/game/units/NAME.cpp`, with all of its code and data;
the smaller files that it includes are ours, and so are the names of the 35. `config/G2FE78/units.tsv` says where they lie in the program and how sure that is.

What is not certain:

- The names of script functions are original; most other names describe what the code does. `docs/names.tsv` lists the origin of every recovered name.
- A few variables and tables that no code uses have a guessed owner or type; a comment says so.
- The code of the functions called `...Dropped...` is a guess: the original linker removed them and left only their constants.

Four files that are embedded in the program are not in this repository: Bink's logo movie, the texture and the glyphs of the font Karavan, and the banner of
the save file. The build takes them from your `main.dol` (`extract` in `config/G2FE78/config.yml`).

## Build

You need

- a disc image of the USA version as `.iso` or NKit `.iso`; convert other formats (`.rvz`, `.ciso`, `.gcz`) first, for example with Dolphin's *Convert File…*
- Python 3.10 or newer, git and [ninja](https://ninja-build.org)
- an internet connection for the first build, which downloads the compilers, [decomp-toolkit](https://github.com/encounter/decomp-toolkit),
  [objdiff](https://github.com/encounter/objdiff) and [wibo](https://github.com/decompals/wibo), and about 300 MB of disk space

```sh
python3 tools/setup/check_disc.py /path/to/Tak2.iso   # checks the image and writes orig/G2FE78/sys/main.dol
python3 configure.py
ninja                                                 # ends with the SHA-1 check of build/G2FE78/main.dol
```

If your system has no ninja: `python3 -m venv .venv && .venv/bin/pip install ninja && export PATH="$PWD/.venv/bin:$PATH"`.
A full build compiles 264 objects, the 35 units of the game and 229 library files, in less than half a minute with 12 jobs on a Ryzen 9 5950X. It is tested on Linux (x86_64) only.

## Layout

| Path | Contents |
|---|---|
| `src/`, `include/` | the sources; `include/game` and `include/math` have the classes of the game, `include/sdk` those of the SDK |
| `config/G2FE78/` | `splits.txt`: the address ranges of each file. `symbols.txt`: the names. `cxx_names.tsv`: what the compiler calls methods, constructors and vtables. `libs/`: the flags of the libraries |
| `configure.py`, `tools/` | the build. The linker is mwld; `tools/sn_sda.py` prepares the objects so that the result is that of SN's linker |
| `tools/match/` | `unit.py` compares a unit with the game, `strict.py` a single file; `cstr.py`, `fconst.py` and `ab_str.py` print data of `main.dol`; `litcheck.py` looks for wrong float constants |
| `tests/` | tests of these tools |
| `docs/` | see below |

- `docs/source_layout.md`: the headers, the units, the naming and the traps of the compiler. Read it before you change something.
- `docs/how_the_game_runs.md`: start, threads, frames, sound, levels.
- `docs/libraries.md`: how the libraries are set up.
- `docs/names.tsv`: where each name comes from.
- The other files are the general guides of [dtk-template](https://github.com/encounter/dtk-template).

## Changing the sources

`main.dol` must stay byte-identical.

```sh
python3 tools/match/unit.py NAME                  # compares src/game/units/NAME.cpp with the game: functions, then each data section
python3 tools/match/unit.py NAME --diff FUNCTION  # the instructions of one function
python3 tools/match/unit.py --all                 # all 35 units
python3 -m unittest discover -s tests             # after a change to the tools
```

`unit.py` takes a few seconds and needs no link, but the tools that the first `ninja` downloads. Everything in a unit depends on what stands before it, so check the
whole unit after each change, not only the function. A header can change every unit that includes it: then run `ninja`.
A new name goes into `symbols.txt`, the sources and `docs/names.tsv`.

Never commit files from the disc or made from them. Before you publish a fork, run `python3 tools/setup/audit.py /path/to/Tak2.iso`: it compares every tracked
file with your disc and looks for personal paths and secrets. Its known findings are the number tables in the library code (`src/bink`, `src/dolphin`, `src/libm`).

## Credits

- The project began from [liam02k/tak2](https://github.com/liam02k/tak2) (GPL-3.0).
- The build system is [dtk-template](https://github.com/encounter/dtk-template) with [decomp-toolkit](https://github.com/encounter/decomp-toolkit).
- Library code comes from [doldecomp/dolsdk2004](https://github.com/doldecomp/dolsdk2004), [projectPiki/pikmin2](https://github.com/projectPiki/pikmin2),
  [doldecomp/mkdd](https://github.com/doldecomp/mkdd), [bfbbdecomp/bfbb](https://github.com/bfbbdecomp/bfbb), [karamzov123/fzero-gx-decomp](https://github.com/karamzov123/fzero-gx-decomp),
  [dbalatoni13/nfsmw](https://github.com/dbalatoni13/nfsmw), [emoose/re4](https://github.com/emoose/re4), [mitsevox/n100f](https://github.com/mitsevox/n100f),
  [mitsevox/mvp2005](https://github.com/mitsevox/mvp2005) and
  [thebabyhippo303/dbzsagas-decomp](https://github.com/thebabyhippo303/dbzsagas-decomp). `THIRD_PARTY.md` says what is from where, with the licences.

## Legal

This project is for interoperability and preservation. It ships no game assets and no disc files. The library code in it (Nintendo's SDK, SN Systems' runtime,
Bink) is decompiled, comes from the projects credited in `THIRD_PARTY.md` and belongs to its owners. *Tak 2: The Staff of Dreams* belongs to its rights holders;
this project is not affiliated with or endorsed by them.

License: this project's own code is under the GNU General Public License v3.0 (`LICENSE`); third-party components keep their own licenses (`THIRD_PARTY.md`).
