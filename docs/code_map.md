# Where to find what

The game was compiled from 35 large source files. `src/game/units/` has one file for each of them, a *unit*. A unit mostly just includes smaller files, which are sorted by subject into 20 folders.
To find something, start with the folders.

## The folders

| Folder in `src/game/` | Contents |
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
| `paths` | Splines, and the objects that move along them |
| `physics` | Rigid bodies, contacts, wheel forces, bone chains, cloth |
| `script` | The interpreter of the animation scripts and the functions that scripts call |
| `sound` | Sound effects, music, voices, streams, occlusion |
| `world` | The level as a whole: loading, updating, lighting, water |

## The units

With the size of their code. `config/G2FE78/units.tsv` has their address ranges.

**Gameplay and menus**

| Unit | Contents |
|---|---|
| `game` | 1,361 KB. More than a third of the program: avatar, creatures, devices, weapons, cameras, main and pause menus, cutscenes, the world |
| `actors` | 132 KB. Actor models and sounds, protagonists and how they are grouped, bone chains |
| `menus` | 87 KB. Building blocks of the menus: fonts, text, lists, panels, the debug menu |
| `cameras` | 36 KB. Camera manager, engine cameras, cinematic camera, camera shake |
| `dead_mode` | 4 KB. The state of a dead avatar |
| `telescope_state` | 3 KB. Looking through a telescope |
| `actor_search` | 2 KB. Searches for the nearest actor |
| `stick_camera` | 1 KB. A camera that looks at the player from the place of another actor |

**Graphics**

| Unit | Contents |
|---|---|
| `models` | 264 KB. Models, skeletons and animation, level databases, scene, shadows, particles, the script interpreter |
| `world_effects` | 179 KB. Water, decals, leaves, lens flares, tire tracks, screen ripples |
| `renderer` | 63 KB. Render state, textures, materials, video |
| `debug_draw` | 17 KB. Drawing for debugging, and small things beside it: task switch, hash function, sound effects |
| `distortion` | 10 KB. Discs that distort the picture |
| `movie_player` | 3 KB. Plays movies |
| `fmv_queue` | 2 KB. The queue of full screen movies |

**Scripts**

| Unit | Contents |
|---|---|
| `script_natives` | 219 KB. Functions that scripts call, with the actor classes `CFloater`, `CMover` and `CSimple` |
| `actor_scripts` | 125 KB. Functions that scripts call: avatar, cameras, cutscenes, fighters, pickups, levels |
| `creature_scripts` | 36 KB. Animals, frog and squirrel, bridges and cages |
| `register_natives` | 14 KB. Registers all of these functions under their names |
| `level_scripts` | 6 KB. Scripts of single levels |

**Engine**

| Unit | Contents |
|---|---|
| `collision` | 125 KB. Pairs of shapes, terrain, queries |
| `sound` | 68 KB. Sound manager and driver, streams, voices |
| `rigid_body` | 28 KB. Rigid bodies and their contacts |
| `runtime` | 23 KB. Heaps, files, tasks, profiler |
| `console` | 22 KB. Console and variables |
| `resources` | 21 KB. Events, partitions, tuning tables, random numbers. It also contains zlib (another 26 KB) |
| `engine` | 16 KB. `main`, main loop, controllers, memory card |
| `zones` | 16 KB. Zones, contact points, ray queries |
| `matrix` | 15 KB. Matrices and quaternions |
| `paths` | 14 KB. Splines, Bezier paths, their manager |
| `geometry` | 12 KB. Curves, clipping, fitting planes |
| `math_util` | 6 KB. Polynomials, linear equations, ballistic paths |
| `debug_windows` | 5 KB. Text windows with debug output |
| `voice_over_db` | 3 KB. The table of voice-over lines |
| `copied_bezier_path` | 1 KB. A path that keeps its original points |

## The rest of the repository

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

The game, Bink and the C libraries are compiled with SN Systems' ProDG, a GCC 2.95; the Dolphin SDK with Metrowerks CodeWarrior. For ProDG we use version 3.9.3. The versions from 3.5 on gave the same
code wherever we compared them, so the game's exact version is not known. The linker is CodeWarrior's mwld; `tools/sn_sda.py` prepares the objects so that the result is that of SN's linker.

## What is certain and what is not

A match proves that this source compiles to the original program. It does not prove that the original source looked like this.

- **Names.** The 1,172 names under which the game registers its script functions are original. The library functions have the names from their sources, except those of the XML reader, which are ours.
  Most other names are ours too and describe what the code does. `docs/names.tsv` gives the origin of about 12,400 names; most data without an entry are strings and constants still called `lbl_ADDRESS`.
- **Files.** Where one of the 35 files ends and the next begins can be seen in the program; `units.tsv` says how sure each border is. Their names, and the smaller files they include, are ours.
- **Unused variables.** For a few variables and tables that no code uses, we had to guess the type or the file they belong to. A comment marks each one.
- **Lost functions.** The original linker removed some functions and left only their constants. Functions with `Dropped` in their name stand in for them; their code is a guess.
- **Embedded files.** Four files inside the program are not in the source: Bink's logo movie, the texture and the glyphs of the font Karavan, and the banner of the save file. The build takes them from your own `main.dol`.
