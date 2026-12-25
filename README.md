# Tak 2: The Staff of Dreams — decompilation and native macOS port

This repository holds two connected projects for the GameCube game *Tak 2: The Staff of Dreams* (USA, game ID **G2FE78**):

1. **A matching decompilation.** C++ source for the game's code that the original compiler (SN Systems ProDG 3.9.3, GCC 2.95)
   turns back into byte-identical machine code. `python3 configure.py && ninja` rebuilds `main.dol` and checks its SHA-1.
2. **A native port for Apple Silicon Macs.** A runtime that runs the game on macOS: a Gekko (PowerPC) interpreter, an
   ahead-of-time (AOT) translator that turns every game function into C++ at build time, about 2,700 decompiled functions
   compiled natively for the host, the Dolphin SDK replaced by high-level emulation, and graphics, audio, pads and memory card
   on [Aurora](https://github.com/encounter/aurora) (WebGPU/Metal, SDL3). A SwiftUI launcher wraps it all in a normal `.app`.

**No game data is included.** No disc image, no `main.dol`, no extracted files, no translated code. You build everything from
**your own copy** of the game, and the result is for your own use only.

## Requirements

- A Mac with Apple Silicon (M1 or newer), **macOS 13 Ventura or newer**
- Xcode Command Line Tools (`xcode-select --install`): clang, swiftc, git, codesign
- Python 3.10 or newer (python.org or Homebrew)
- An internet connection for the first build (Aurora, Dawn, SDL3, ninja and cmake are downloaded)
- About 3 GB of free disk space (the build tree is ~1 GB; the app clones your disc image, which costs no extra space on APFS).
  The first build took about 10 minutes on an Apple Silicon Mac with 8 parallel jobs (the AOT translation of the whole game is a lot of C++)
- Your own disc image of **Tak 2: The Staff of Dreams, GameCube, USA (G2FE78)** as `.iso` or NKit `.iso`.
  Other formats (`.rvz`, `.ciso`, `.gcz`) must be converted to ISO first, for example with Dolphin's *Convert File…*.
- Optional: an `ffmpeg` with the Bink decoder (`brew install ffmpeg`) so the game's movies play; without it they are skipped.

## Build

```sh
git clone <this repository> tak2 && cd tak2
./build.sh /path/to/your/Tak2.iso
```

That one command:

1. checks the disc is G2FE78 and that its `main.dol` has SHA-1 `ef623a8ce7bbc1e320bacae8ea62be4664ec92c6` (any other
   revision or region is refused), writes `orig/G2FE78/sys/main.dol` and links `orig/G2FE78/game.iso` to your image;
2. creates `.venv` with ninja and cmake;
3. clones Aurora at a pinned commit into `deps/aurora` and applies `patches/aurora/`;
4. writes the runtime's function tables from the DOL (`build/port/env`);
5. converts the decompiled functions listed in `runtime/overrides_app.txt` into host C++ (`runtime/generated/`);
6. translates every game function to C++ ahead of time (`runtime/aot/`, `runtime/aot_full/`);
7. builds the runtime and wraps it with the launcher into **`~/Applications/Tak 2.app`**.

Options are environment variables: `TAK2_APP=/other/place/Tak 2.app`, `TAK2_JOBS=N` (parallel compiles),
`TAK2_FFMPEG=/path/to/ffmpeg`, `TAK2_NO_APP=1` (stop after `build/port/app_stage`). Re-running is safe and incremental.
All generated files land in gitignored folders; never commit them. The app bundle contains a clone of your disc image:
don't share it.

Saves (memory card, save states, settings) live in `~/Library/Application Support/Tak2 Port/`. In game: F5/Cmd+S save
state, F8/Cmd+L load, Cmd+1..8 slots, F9/Cmd+G original vs enhanced picture, Ctrl+Cmd+F fullscreen.
Level Select needs per-level save states made from your disc (`tools/port/make_states.sh`, then `./build.sh` again).
Launcher artwork and an app icon are optional: put your own `logo.png`, `background.jpg`, `box.png`, `icon.png` in
`build/port/art/` before building.

For working on the runtime without the app, see `runtime/README.md` and `docs/port/` (`runtime.md`, `aot.md`, `shell.md`,
`audio.md`, `display.md`, `memory-model.md`, `hybrid.md`, `portability.md`).

## Progress

Every function of the game's executable has source code that compiles to the original machine code, and the rebuilt
`main.dol` is byte-identical (SHA-1 checked by every build):

| Code | Source | Files |
|---|---|---:|
| The game, 0x800034A0–0x80188030 and 0x801AADF0–0x8030B950 (9,178 functions) | `src/game/`: 35 units, and their parts in 22 folders by subject | 597 |
| zlib 1.1.4, included in the unit `resources` | `src/zlib/` | 13 |
| Nintendo's Dolphin SDK | `src/dolphin/`, `src/Runtime/` | 103 |
| C library and maths (newlib 1.8.2), GCC support library | `src/libc/`, `src/libm/`, `src/libgcc/` | 97 |
| SN Systems' runtime | `src/libsn/` | 12 |
| Bink video | `src/bink/` | 16 |
| XML reader | `src/xml/` | 1 |

`docs/source_layout.md` explains the headers, the naming and the compiler's traps. The names of script functions are original;
most other names describe what the code does. `docs/names.tsv` lists the origin of every recovered name.

The game was compiled from 35 large source files. Each is rebuilt as one object, `src/game/units/NAME.cpp`, with all of its code and data;
the smaller files that it includes are ours. The names of the 35 files are ours too; `config/G2FE78/units.tsv` says where
they lie in the program and how sure that is.
A few variables and tables that no code uses have a guessed owner or type; a comment says so. The code of the functions called `...Dropped...` is a guess:
the original linker removed them and left only their constants.

Nothing of the program is copied from your `main.dol` except four files that are embedded in it: Bink's logo movie, the texture and the glyphs of the font
Karavan, and the banner of the save file. The build extracts them (`extract` in `config/G2FE78/config.yml`); they are not in this repository. See
`docs/libraries.md` for how the libraries are set up and `THIRD_PARTY.md` for where they come from.

**The macOS port does not build from this branch.** Its tools (`build.sh`, `tools/port/`, `runtime/overrides_app.txt`) convert
decompiled functions by file name, `src/game/fn_ADDRESS.cpp`. Use the branch `matching`, which keeps one function per file.

## Contributing

### Set up the decompilation

After `./build.sh` (or just `python3 tools/setup/check_disc.py /path/to/Tak2.iso` for the decomp alone):

```sh
python3 -m venv .venv && .venv/bin/pip install ninja
export PATH="$PWD/.venv/bin:$PATH"
python3 configure.py && ninja      # downloads dtk, objdiff, wibo and the compilers; ends with the main.dol SHA-1 check
```

The compiler is SN ProDG 3.9.3 run under [wibo](https://github.com/decompals/wibo), flags `-O2 -ffast-math`, C++ with
g++ 2.95's ABI (old non-thunk vtables). The linker is mwld; `tools/sn_sda.py` adapts small-data relocations to SN's layout.
A full build compiles 264 objects: the 35 units of the game and 229 library files.

### Changing the sources

The rebuilt `main.dol` must stay byte-identical: `ninja` ends with the SHA-1 check. Read `docs/source_layout.md` first.

    python3 tools/match/unit.py NAME                 # compares src/game/units/NAME.cpp with the game: functions, then each data section
    python3 tools/match/unit.py NAME --diff FUNCTION # the instructions of one function

takes a few seconds and needs no link. Everything in a unit depends on what stands before it, so check the whole unit after each change, not only the
function. A header can change every unit that includes it: then run `ninja`. `config/G2FE78/splits.txt` has the address ranges of each file,
`config/G2FE78/symbols.txt` the names, and `config/G2FE78/cxx_names.tsv` what the compiler calls methods, constructors and vtables. A new name goes into
`symbols.txt`, the sources and `docs/names.tsv`.

`tools/match/strict.py` compares a single file, `cstr.py`, `fconst.py` and `ab_str.py` print data of `main.dol`. The other helpers in `tools/match/`,
`tools/claim.py` and `docs/address_order_log.tsv` expect one function per file (branch `matching`).

No generated or disc-derived files. Before publishing a fork or release, run `python3 tools/setup/audit.py /path/to/Tak2.iso`: it
checks every tracked file against your disc (file hashes, DOL contents, headers) and for personal paths and secrets.

## Legal

This project is for interoperability and preservation. It ships no game assets and no disc files. The library code in it
(Nintendo's SDK, SN Systems' runtime, Bink) is decompiled, comes from the projects credited in `THIRD_PARTY.md` and belongs to its owners;
you need your own copy of the game to build it. *Tak 2: The Staff of Dreams* belongs to its rights holders; this project is
not affiliated with or endorsed by them. License: this project's own code is under the GNU General Public License v3.0 (`LICENSE`); third-party components keep their own licenses
(`THIRD_PARTY.md`).
