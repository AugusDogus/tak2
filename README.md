# Tak 2: The Staff of Dreams: decompilation and native port for macOS and Linux

This repository holds two connected projects for the GameCube game *Tak 2: The Staff of Dreams* (USA, game ID **G2FE78**):

1. **A matching decompilation.** C++ source for the game's code that the original compiler (SN Systems ProDG 3.9.3, GCC 2.95)
   turns back into byte-identical machine code. `python3 configure.py && ninja` rebuilds `main.dol` and checks its SHA-1.
2. **A native port for Macs with Apple Silicon and for Linux.** An ahead-of-time (AOT) translator turns the machine code of every game
   function into C++ at build time. A runtime replaces the Dolphin SDK by its own code, with graphics, pads and memory card on
   [Aurora](https://github.com/encounter/aurora) (WebGPU on Metal or Vulkan, SDL3).

The two are independent: the app is built from your disc alone and contains no code from `src/`. (On the branch `matching`, which keeps one function
per file, the port can also run decompiled functions in place of translated ones: `docs/port/hybrid.md`.)

**No game data is included.** No disc image, no `main.dol`, no extracted files, no translated code. You build everything from
**your own copy** of the game, and the result is for your own use only.

## Requirements

- Your own disc image of **Tak 2: The Staff of Dreams, GameCube, USA (G2FE78)** as `.iso` or NKit `.iso`.
  Other formats (`.rvz`, `.ciso`, `.gcz`) must be converted to ISO first, for example with Dolphin's *Convert File…*.
- Python 3.10 or newer, git, and an internet connection for the first build (Aurora, Dawn, ninja, cmake and some libraries are downloaded)
- Optional: an `ffmpeg` with the Bink decoder so the game's movies play; without it they are skipped.

**Linux**

- clang with C++20 (gcc needs up to 12 GB of memory and 6 minutes for a single file of the translated code), `pkg-config`, Python's `venv` module (Debian, Ubuntu: package `python3-venv`)
- SDL 3.4 or newer with its headers. If the system has none, SDL is built too; `build.sh` then names the development packages it needs
- A graphics card with a Vulkan driver; a Wayland or X11 desktop
- About 1 GB of disk space, 4 GB of memory. The first build took about a minute and a half with 16 parallel jobs on a Ryzen 9 5950X

Built and tested on an Arch-based x86_64 system with an NVIDIA card. Other distributions, AMD and Intel graphics and arm64 are untested.

**macOS**

- A Mac with Apple Silicon (M1 or newer), **macOS 13 Ventura or newer**
- Xcode Command Line Tools (`xcode-select --install`): clang, swiftc, git, codesign
- About 3 GB of free disk space (the build tree is ~1 GB; the app clones your disc image, which costs no extra space on APFS).
  The first build took about 10 minutes on an Apple Silicon Mac with 8 parallel jobs

## Build

```sh
git clone <this repository> tak2 && cd tak2
./build.sh /path/to/your/Tak2.iso
```

That one command says what it needs and what is missing, then:

1. checks the disc is G2FE78 and that its `main.dol` has SHA-1 `ef623a8ce7bbc1e320bacae8ea62be4664ec92c6` (any other
   revision or region is refused), writes `orig/G2FE78/sys/main.dol` and links `orig/G2FE78/game.iso` to your image;
2. creates `.venv` with ninja and cmake;
3. clones Aurora at a pinned commit into `deps/aurora` and applies `patches/aurora/`;
4. writes the runtime's function tables from the DOL (`build/port/env`);
5. translates every game function to C++ ahead of time (`runtime/aot/`, `runtime/aot_full/`);
6. builds the runtime and makes the app: **`build/port/linux/tak2`** on Linux, **`~/Applications/Tak 2.app`** on macOS.

Re-running is safe and incremental. `TAK2_JOBS=N` sets the number of parallel compiles. All generated files land in gitignored folders; never commit
them. The app contains data from your disc: don't share it.

### Linux: install, play, settings

```sh
build/port/linux/tak2        # play without installing
./build.sh --install         # copy the app to ~/.local (TAK2_PREFIX=DIR: elsewhere) with an entry in the desktop's menu
```

The installed app clones the disc image where the file system can (btrfs, xfs), else it uses your image where it lies. If you move the image, start the game
once with `tak2 --disc /new/place/Tak2.iso`. The installer prints the command that removes the app again.

| what | where |
|---|---|
| memory card, save states, log of the last run | `~/.local/share/tak2` (`$XDG_DATA_HOME/tak2`) |
| settings (`tak2.conf`, every key is explained in the file) | `~/.config/tak2` (`$XDG_CONFIG_HOME/tak2`) |
| compiled graphics pipelines (made when a level first needs them: short stops the first time) | `~/.cache/tak2` (`$XDG_CACHE_HOME/tak2`) |

Keys (player 1): Return = A, Backspace = B, X, C = Y, Space = Start, WASD = stick, arrows = D-pad; any gamepad SDL knows works too (`docs/port/controls.md`).
Two players: two gamepads, or `keyboard = 2` in the settings and one gamepad. The split screen shows the game's own 30 pictures a second.
Esc or the pad's Back button opens a menu with save states, settings and Quit. F5 / F8 save and load a state, F6 / F7 choose the slot, F9 compares with the
original picture, F11 switches full screen. X + B + START held for a second reset the game, as on the console: it starts again from the title, and what was not saved is lost.

### macOS

`TAK2_APP="/other/place/Tak 2.app"`, `TAK2_FFMPEG=/path/to/ffmpeg` (`brew install ffmpeg`) and `TAK2_NO_APP=1` (stop after `build/port/app_stage`) are options
in the environment. A SwiftUI launcher starts the game and keeps its settings.
Saves (memory card, save states, settings) live in `~/Library/Application Support/Tak2 Port/`. In game: F5/Cmd+S save
state, F8/Cmd+L load, Cmd+1..8 slots, F9/Cmd+G original vs enhanced picture, Ctrl+Cmd+F fullscreen.
Level Select needs per-level save states made from your disc (`tools/port/make_states.sh`, then `./build.sh` again).
Launcher artwork and an app icon are optional: put your own `logo.png`, `background.jpg`, `box.png`, `icon.png` in
`build/port/art/` before building. The macOS app has not been rebuilt since it stopped using decompiled functions.

For working on the runtime without the app, see `runtime/README.md` and `docs/port/` (`runtime.md`, `aot.md`, `shell.md`,
`audio.md`, `display.md`, `memory-model.md`, `portability.md`).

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

The port's tools that compile decompiled functions for the host (`tools/port/gen_overrides.py`, `hybrid_scan.py`, `verify_*`) expect one function per file,
`src/game/fn_ADDRESS.cpp`. They work on the branch `matching` only; `build.sh` does not need them.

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
