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
| The game, 0x800034A0–0x80188000 and 0x801AADF0–0x8030B950 | `src/game/`, one function per file | 9,180 |
| zlib 1.1.4 | `src/zlib/` | 12 |
| Nintendo's Dolphin SDK | `src/dolphin/`, `src/Runtime/` | 101 |
| C library and maths (newlib 1.8.2), GCC support library | `src/libc/`, `src/libm/`, `src/libgcc/` | 92 |
| SN Systems' runtime | `src/libsn/` | 10 |
| Bink video | `src/bink/` | 15 |
| XML reader | `src/xml/` | 1 |

Not done: most of the game's own data is still taken from your `main.dol` at build time. See `docs/libraries.md` for how the
libraries are set up and `THIRD_PARTY.md` for where they come from.

Port: 4,681 decompiled functions have been verified live in the running game against the original code
(`docs/port/verified_list.txt`); the app enables 2,671 of them natively (`runtime/overrides_app.txt`) and runs every other
function as AOT-translated PowerPC.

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
A full build compiles about 9,200 units; give ninja a modest `-j` (ProDG under wibo is heavy).

### Claim a function first

Every function is one unit, `src/game/fn_XXXXXXXX.cpp`. Before you start, claim it so nobody else works on it:

```sh
python3 tools/claim.py fn_80012345 --who your-github-name   # atomic: fails if someone holds it
git add claims/fn_80012345 && git commit -m "claim fn_80012345" && git push   # a draft PR is fine
python3 tools/claim.py --list
```

Release it with `--release` if you stop. A claim on a function that already has a unit is stale once that unit lands.
The claim is an atomic `mkdir`, so it also works as a lock between several local sessions sharing one checkout.

### Matching workflow

1. Read the original: `python3 tools/match/fn.py 80012345` prints the function's assembly (after a `ninja` build).
2. Write `src/game/fn_80012345.cpp`. Declare callees and globals with their dtk names inside `extern "C"`, use the shared
   types in `include/` (`math/vec.h`, `game/*.h`) and the `port/types.h` types (`S32`, `F32`, `GP(T)` …) for guest data,
   so the unit also compiles for the host.
3. Score it: `PRODG_FLAGS="-O2 -ffast-math" python3 tools/match/score.py src/game/fn_80012345.cpp fn_80012345` (instruction
   diff against the DOL, relocations resolved against `symbols.txt`).
4. At 100%: `python3 tools/match/add_unit.py fn_80012345 <size_hex> src/game/fn_80012345.cpp` adds the unit to `splits.txt`
   and `configure.py`; `tools/match/check.sh` then rebuilds, checks the DOL SHA-1 and lists any Matching unit below 100%.
   A function counts as matched **only** when objdiff says 100% **and** the whole DOL hash still matches.
5. Not matching after a few honest attempts (project rule: four attempts without improvement, eight at most)? Keep the best
   version as an **Equivalent** unit (`add_unit.py … --equivalent`). Equivalent units must pass the differential tester:
   `python3 tools/match/ppcdiff.py fn_80012345 src/game/fn_80012345.cpp` runs the original and your code in one PowerPC
   interpreter on identical random inputs and compares calls, memory writes and results (0 different, >0 identical, and
   real coverage: `PPCUNCOV=1` lists original instructions never reached). `tools/match/ao_add.py` does steps 4–5 and logs
   the result in `docs/address_order_log.tsv`.
6. Check the host side too: `python3 tools/match/hostdiff.py fn_80012345 src/game/fn_80012345.cpp` compiles the unit for
   the Mac and compares it with the original in the port's emulator (byte order and pointer-size mistakes).

Other helpers in `tools/match/`: `fconst.py` (read float constants from the DOL), `litcheck.py`, `retlive.py` (return
values and arguments the callers really use), `vslotaudit.py` / `offaudit.py` / `symaudit.py` (static audits of Equivalent
units), `families.py` / `stamp.py` / `groups.py` (pattern families and duplicate groups). `docs/port/hybrid.md` and
`docs/port/portable_source.md` explain how decompiled units become native code in the port.

Pull requests: one function (or one small family) per commit, the DOL hash must match, and no generated or disc-derived
files. Before publishing a fork or release, run `python3 tools/setup/audit.py /path/to/Tak2.iso`: it checks every tracked
file against your disc (file hashes, DOL contents, headers) and for personal paths and secrets.

## Legal

This project is for interoperability and preservation. It ships no game assets and no disc files. The library code in it
(Nintendo's SDK, SN Systems' runtime, Bink) is decompiled, comes from the projects credited in `THIRD_PARTY.md` and belongs to its owners;
you need your own copy of the game to build it. *Tak 2: The Staff of Dreams* belongs to its rights holders; this project is
not affiliated with or endorsed by them. License: this project's own code is under the GNU General Public License v3.0 (`LICENSE`); third-party components keep their own licenses
(`THIRD_PARTY.md`).
