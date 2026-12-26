# Tak 2: The Staff of Dreams

[![Check]][actions] [![Matching]](#status) [![License]](LICENSE) [![Discord Badge]][discord]

[Check]: https://github.com/AugusDogus/tak2/actions/workflows/check.yml/badge.svg
[actions]: https://github.com/AugusDogus/tak2/actions/workflows/check.yml
[Matching]: https://img.shields.io/badge/main.dol-100%25%20matching-brightgreen
[License]: https://img.shields.io/badge/license-GPL--3.0-blue
[Discord Badge]: https://img.shields.io/discord/727908905392275526?color=%237289DA&logo=discord&logoColor=%23FFFFFF
[discord]: https://discord.gg/hKx3FJJgrV

A complete matching decompilation of *Tak 2: The Staff of Dreams* for the Nintendo GameCube.

The whole program is built from source, the game itself from readable C++. The result is a `main.dol` that is identical, byte for byte, to the one on the disc:

| Version | Game ID | SHA-1 of `main.dol` |
|---|---|---|
| USA | `G2FE78` | `ef623a8ce7bbc1e320bacae8ea62be4664ec92c6` |

> [!IMPORTANT]
> This repository contains no game assets: no disc image, executable, models, textures, sounds or movies. You need your own copy of the game to build it.
> As in every matching decompilation, the source does include the text and the number tables that are part of the program's code.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="assets/progress-dark.svg">
  <img src="assets/progress.svg" width="1024" alt="Treemap of the code in main.dol: 35 units of the game and the libraries, all built from source">
</picture>

<sub>Each rectangle is one source file of the game or one library; its area is the size of its code. The colours are our grouping.</sub>

- [Status](#status)
- [Requirements](#requirements)
- [Building](#building)
- [Checking a change](#checking-a-change)
- [How the code is organised](#how-the-code-is-organised)
- [Documentation](#documentation)
- [Contributing](#contributing)
- [Credits](#credits)
- [License](#license)

## Status

The decompilation is complete: all of the code and data is linked from source, and every build checks the SHA-1. What is left is making the source easier to read.

Matching proves that the source does the same as the original. It does not prove that the original looked like this:

- **Names.** The 1,172 names under which the game registers its script functions are original, and the library functions have the names from their sources. Most others are ours and
  describe what the code does. [`docs/names.tsv`](docs/names.tsv) gives the origin of each.
- **Files.** The game was compiled from 35 large source files. Their borders come from the program; their names and the smaller files they include are ours.
  [`units.tsv`](config/G2FE78/units.tsv) says how sure each border is.
- **Unused variables.** A few variables and tables that no code uses have a guessed owner or type. A comment says so.
- **Lost functions.** The original linker removed some functions and left only their constants. Functions with `Dropped` in their name stand in for them; their code is a guess.

Four files embedded in the program are not in this repository: Bink's logo movie, the texture and the glyphs of the font Karavan, and the banner of the save file.
The build takes them from your own `main.dol`.

## Requirements

- git, [Python](https://www.python.org/downloads/) 3.12 or newer, and [ninja](https://ninja-build.org)
- a disc image of the USA version as `.iso`. Convert other formats (`.rvz`, `.ciso`, `.gcz`) first, for example with *Convert File…* in [Dolphin](https://dolphin-emu.org)
- about 350 MB of disk space, and an internet connection for the first build, which downloads the compilers and tools

| System | State |
|---|---|
| Linux, x86-64 | Works. The only system on which the build was run |
| macOS | Untested. All the tools exist for it |
| Windows | Untested, and some of our scripts cannot work there. Try WSL 2 first |
| Linux, ARM | Does not work as it is: there is no ARM build of the wibo version we use |

[`docs/dependencies.md`](docs/dependencies.md) has the details, and how to get ninja without installing it system-wide.

## Building

1. Clone the repository:

   ```sh
   git clone https://github.com/AugusDogus/tak2.git
   cd tak2
   ```

2. Check your disc image. This also copies `main.dol` out of it, to `orig/G2FE78/sys/`, the only file the build needs from the disc:

   ```sh
   python3 tools/setup/check_disc.py /path/to/Tak2.iso
   ```

3. Configure and build:

   ```sh
   python3 configure.py
   ninja
   ```

The build is right if it says

```
build/G2FE78/main.dol: OK
```

The first build, with the downloads, took 20 seconds with 12 jobs on a Ryzen 9 5950X. The progress report printed at the end shows less than 100% "matched";
that is about how objdiff compares, not about the result ([explanation](docs/contributing.md#objdiff)).

## Checking a change

The one rule: `main.dol` must stay identical. `unit.py` compares a source file with the game, function by function and then its data, without linking:

```sh
python3 tools/match/unit.py dead_mode                               # one unit, about a second
python3 tools/match/unit.py dead_mode --diff AvatarDeadMode__Begin  # the instructions of one function
python3 tools/match/unit.py --all                                   # all 35, about a minute
```

Look at the whole unit, not only at the function you changed: a new constant or string moves everything behind it. After a change to a shared header, run `ninja`.

[objdiff](https://github.com/encounter/objdiff) works well for the libraries, but only in part for the game's own units.
[`docs/contributing.md`](docs/contributing.md#objdiff) says why, and how to get a side by side view of a game function.

## How the code is organised

`src/game/units/` has one file for each of the 35 source files of the original. A unit contains almost no code of its own: it includes its parts, which lie in 20 folders by subject.

| Folder in `src/game/` | What it is about |
|---|---|
| `actors` | Everything that moves or can be used in a level: the actor classes and their manager, movers, fighters, weapons and missiles, pickups, breakable objects |
| `avatar` | The player characters: input, movement, swimming, ropes and ziplines, animal guises, the snowboard, inventory |
| `camera` | The cameras: following, cinematic, on paths, on the snowboard |
| `collision` | Shapes, terrain, queries and zones |
| `creatures` | Enemies and their states, animals, bees, and the scripts of single creatures |
| `devices` | Catapults, trampolines, bridges, ropes, ziplines, plants, triggers, wheels |
| `dinky` | The Dinky games, the mini games for one or two players |
| `effects` | Particles, decals, shadows on the ground, leaves, splashes, trails, distortion |
| `engine` | `main`, the main loop, memory, tasks, controllers, events, the console and its variables |
| `files` | Disc files, level databases and partitions, the memory card, saved games |
| `graphics` | Renderer, textures, materials, lights, shadows, the scene, movies |
| `level` | Cutscenes, hints, the loading screen, persistent data, scripts of single levels |
| `math` | Vectors, matrices, geometry, noise, random numbers |
| `menus` | Main menu, pause menu, options, the display during play, text and fonts |
| `models` | Skeletons, animation, attachments |
| `paths` | Splines and what follows them |
| `physics` | Rigid bodies, contacts, wheel forces, bone chains, cloth |
| `script` | The interpreter of the animation scripts and the functions that scripts call |
| `sound` | Sound effects, music, voices, streams, occlusion |
| `world` | The level as a whole: loading, updating, lighting, water |

<details>
<summary><b>The 35 units</b>, with the size of their code</summary>

| Unit | KB | Contents |
|---|---:|---|
| **Gameplay and menus** | | |
| `game` | 1,361 | More than a third of the program: avatar, creatures, devices, weapons, cameras, main and pause menus, cutscenes, the world |
| `actors` | 132 | Actor models and sounds, protagonists and how they are grouped, bone chains |
| `menus` | 87 | Building blocks of the menus: fonts, text, lists, panels, the debug menu |
| `cameras` | 36 | Camera manager, engine cameras, cinematic camera, camera shake |
| `dead_mode` | 4 | The state of a dead avatar |
| `telescope_state` | 3 | Looking through a telescope |
| `actor_search` | 2 | Searches for the nearest actor |
| `stick_camera` | 1 | A camera that looks at the player from the place of another actor |
| **Graphics** | | |
| `models` | 264 | Models, skeletons and animation, level databases, scene, shadows, particles, the script interpreter |
| `world_effects` | 179 | Water, decals, leaves, lens flares, tire tracks, screen ripples |
| `renderer` | 63 | Render state, textures, materials, video |
| `debug_draw` | 17 | Drawing for debugging, and small things beside it: task switch, hash function, sound effects |
| `distortion` | 10 | Discs that distort the picture |
| `movie_player` | 3 | Plays movies |
| `fmv_queue` | 2 | The queue of full screen movies |
| **Scripts** | | |
| `script_natives` | 219 | Functions that scripts call, with the actor classes `CFloater`, `CMover` and `CSimple` |
| `actor_scripts` | 125 | Functions that scripts call: avatar, cameras, cutscenes, fighters, pickups, levels |
| `creature_scripts` | 36 | Animals, frog and squirrel, bridges and cages |
| `register_natives` | 14 | Registers all of these functions under their names |
| `level_scripts` | 6 | Scripts of single levels |
| **Engine** | | |
| `collision` | 125 | Pairs of shapes, terrain, queries |
| `sound` | 68 | Sound manager and driver, streams, voices |
| `rigid_body` | 28 | Rigid bodies and their contacts |
| `runtime` | 23 | Heaps, files, tasks, profiler |
| `console` | 22 | Console and variables |
| `resources` | 21 | Events, partitions, tuning tables, random numbers. It also contains zlib (another 26 KB) |
| `engine` | 16 | `main`, main loop, controllers, memory card |
| `zones` | 16 | Zones, contact points, ray queries |
| `matrix` | 15 | Matrices and quaternions |
| `paths` | 14 | Splines, Bezier paths, their manager |
| `geometry` | 12 | Curves, clipping, fitting planes |
| `math_util` | 6 | Polynomials, linear equations, ballistic paths |
| `debug_windows` | 5 | Text windows with debug output |
| `voice_over_db` | 3 | The table of voice-over lines |
| `copied_bezier_path` | 1 | A path that keeps its original points |

</details>

The rest of the repository:

| Path | Contents |
|---|---|
| `src/dolphin/`, `src/Runtime/` | Nintendo's Dolphin SDK and two functions of CodeWarrior's runtime |
| `src/bink/` | Bink video |
| `src/zlib/` | zlib 1.1.4 |
| `src/libc/`, `src/libm/`, `src/libgcc/` | C library and maths (newlib 1.8.2), GCC's support library |
| `src/libsn/` | SN Systems' runtime; five of its files are assembly |
| `src/xml/` | XML reader |
| `include/` | Headers: `game` and `math` for the game, `sdk` for the SDK |
| `config/G2FE78/` | Address ranges of the files (`splits.txt`), names (`symbols.txt`, `cxx_names.tsv`), library flags (`libs/`) |
| `configure.py`, `tools/`, `tests/` | The build, the tools that compare with the game, and their tests |

The compiler is SN Systems' ProDG, a GCC 2.95. We use version 3.9.3; the versions from 3.5 on gave the same code wherever we compared them, so the game's exact version is not known.

## Documentation

- [How the game runs](docs/how_the_game_runs.md): start, threads, frames, sound, levels. A good first read.
- [Source layout](docs/source_layout.md): the headers, the units, the names and the traps of the compiler. Read it before you change something.
- [Contributing](docs/contributing.md): the tools for comparing, objdiff, new names, the audit.
- [Dependencies](docs/dependencies.md): the systems in detail.
- [Libraries](docs/libraries.md): how the library code is set up.
- The other files in `docs/` are general guides from [dtk-template](https://github.com/encounter/dtk-template).

## Contributing

Better names, clearer code and corrected comments are welcome, as long as `main.dol` stays identical. [`docs/contributing.md`](docs/contributing.md) has the steps.
Never commit files from the disc or made from them.

Found a mistake, or have a question about this project? [Open an issue](https://github.com/AugusDogus/tak2/issues). For decompilation in general there is the
[GC/Wii Decompilation Discord][discord]. It belongs to the community, not to this project.

## Credits

- This project started in March 2026. In December it was rebuilt on the code of [liam02k/tak2](https://github.com/liam02k/tak2), about 9,200 files with one function each,
  which were then completed, merged into the original 35 units and named. That code is under the GPL-3.0, and so is this project.
- Tools: [dtk-template](https://github.com/encounter/dtk-template), [decomp-toolkit](https://github.com/encounter/decomp-toolkit), [objdiff](https://github.com/encounter/objdiff) and [wibo](https://github.com/decompals/wibo).
- Much of the library source comes from other decompilation projects. [`THIRD_PARTY.md`](THIRD_PARTY.md) lists what is from where.

## License

This project's own code is under the [GNU General Public License v3.0](LICENSE). Third-party components keep their own licenses, see [`THIRD_PARTY.md`](THIRD_PARTY.md).

This project is for interoperability and preservation. The decompiled library code in it (Nintendo's SDK, SN Systems' runtime, Bink) belongs to its owners.
*Tak 2: The Staff of Dreams* belongs to its rights holders; this project is not affiliated with or endorsed by them.
