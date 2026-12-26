# Source layout

Shared headers for the game sources: `include/math` (vectors, matrices, shapes) and `include/game` (classes of the game).
Every class has one definition. All headers compile together, in any order and each one alone, and none of them
emits code or data. The layout of a class is checked where it is defined with `SIZE_CHECK` and `OFFSET_CHECK` (`game/check.h`).

## Headers

| Header | Contents |
| --- | --- |
| `port/types.h` | `S32`, `F32`, `GP(T)` and the like, names for the types of members and globals |
| `math/vec.h` | `Vec2f`, `Vec3f`, `Vec4f`, `Mtx33` (declarations of its members) |
| `math/mtx.h`, `math/quat.h`, `math/color.h` | `Mat33`, `Mtx44`, the members of `Mtx33`; `Quat`; `Color`, `ColorArgb`, `ColorF` |
| `math/geom.h` | the angle constants; scalar and vector helpers, `Aabb`, `RectXZ`, `Sphere`, `Plane`, `Segment` |
| `math/root_function.h` | `RootFunction`, for the secant root finder |
| `math/perlin_noise.h` | `PerlinNoise` and the generator of the wave signals |
| `math/mtx_times.h` | `Mtx44::Times`, for the files that need it |
| `math/clip_rect.h` | `ClipRect`, which cuts segments |
| `math/plain_calls.h`, `plain_calls_end.h` | make `sinf`, `cosf`, `sqrtf`, `strcpy` ordinary calls: include the first in front of the functions that need them and the second behind |
| `game/heap.h`, `array.h`, `ring.h`, `list.h`, `pool.h` | heap blocks, `RuntimeInfo`; `Array`, `RingRef`, `List`, `IntrusiveList`, `SList`, `Task`; `NodePool`, `MarkPool`, `PoolMark`, `PooledObject` |
| `game/tasks.h` | the running task and the lists of the tasks |
| `game/string.h`, `flags.h`, `functor.h`, `lazy_value.h` | `EzString`, `ToLower`; `Flags`, `Bits`, `Id16`; callbacks; `LazyValue`, computed on demand |
| `game/script.h`, `events.h`, `variables.h` | script threads and `ts_Actor`; class ids, `EventHandler`; console and tuning variables |
| `game/entity.h`, `collision.h`, `query.h` | `CStageEntity`; pairs of shapes, contacts, zones, `CStageStatic`, `CStageTerrain`; the `CQuery` classes, `CCollisionMgr`, `RayHit` |
| `game/collision_shapes.h`, `aabb_pairs.h`, `collision_interface.h` | parts of `collision.h`: shapes and terrain; the pairs of an axis-aligned box; `CollisionInterface`. The unit `collision` includes the second one first, for the order of its vtables |
| `game/pair_tests.h` | inline parts of the tests of the pairs, which read constants of the unit `collision` from memory |
| `game/spatial_tree.h`, `terrain_walk.h` | the recursive functions of the quadtree of the entities, inline for the root; walks over the triangles of the terrain |
| `game/inline/record_table.h` | members of `RecordTable`, the tables of the surface records |
| `game/actor.h`, `actor_mgr.h`, `actor_types.h` | `CActor`, `CProtagonist`, `ActorList`; `CActorMgr`; the table of actor types |
| `game/actor_base.h`, `actor_sound.h`, `actor_list.h`, `protagonist.h` | parts of `actor.h`: `CActor`; `CActorSoundEmitter`; `ActorList`; `CProtagonist` and `ActorInterface`. The unit `actors` includes them one by one, for the order of the vtables |
| `game/contact_list.h`, `collision_interface.h`, `app_state.h` | `PooledListChunk`; `CollisionInterface`, `SingleShapeInterface`; `AppState`: apart, because units need their vtables in different places |
| `game/unit.h` | `UNIT_COPIES`, for the inline functions of which only the unit `game` has copies |
| `game/query_base.h`, `query_aabb.h`, `collision_mgr.h` | `CQuery`, part of `query.h`; `CQueryAabb`; `CCollisionMgr` |
| `game/surface_types.h`, `surface_pairs.h`, `surface_map.h` | names of the surface types; tables for pairs of them; the surfaces of the level geometry |
| `game/simple.h`, `floater.h`, `fighter.h`, `enemy_class.h` | `CSimple`; `PathFollower`, `CFloater`, `CMover`; `CFighter`; `CEnemy` |
| `game/enemy.h` | states, weapons and pieces of `CEnemy`, `EnemyGroup`, helpers of the files about enemies |
| `game/rigid_body.h`, `vehicle.h`, `chain.h` | `CRigidBody`, `ProtagonistGroup`; wheels and axles; bone chains, ropes, cloth, `MeshLOD` |
| `game/weapons.h`, `melee_weapon.h`, `missile.h` | the weapon table, `WeaponDef`, `Weapon`, `WeaponInventory`; `MeleeWeapon`; `ProjectileWeapon`, `CWeapon`, `CMissile` |
| `game/devices.h` | includes the next three rows in the order in which the original defines their classes, which is that of their vtables in `game`, backwards |
| `game/trigger_box.h`, `vol_trigger.h`, `plant.h`, `exploder.h`, `device.h`, `napalm.h` | triggers and volumes; plants; breakable objects and their pieces; shrines and totems; napalm |
| `game/zipline.h`, `trampoline.h`, `teeter.h`, `suspension_bridge.h`, `rope.h` | what an avatar slides, jumps, stands and climbs on; `ZiplineChain` |
| `game/power_cannon.h`, `catapult.h`, `nutcracker.h`, `bee_swarm.h`, `tippy_disc.h` | things to ride; bees; tipping discs |
| `game/river_things.h` | driftwood and Woodies on the river |
| `game/tuning_table.h`, `tuning.h`, `wheel_surfaces.h` | tables of tuning values, `TuningTableOf`; the tyre tables |
| `game/pickups.h`, `floating_body.h` | `CPickup` and its table; `FloatingBody` |
| `game/avatar.h`, `avatar_modes.h` | `CAvatar`; its modes and states, in the order of their vtables: keep that order, also of the headers included in the middle |
| `game/inventory.h`, `avatar_tuning.h`, `avatar_weapons.h` | parts of the avatar: `AvatarInventory` and the items; `AvatarTuning`; `AvatarWeapons` |
| `game/snowboard.h` | tricks, rail states, animations and sounds of the snowboard ride |
| `game/camera_base.h`, `camera.h` | `Camera`; all the cameras, `CCameraMgr`, `View`, `Frustum`, `Scene` |
| `game/camera_lod.h`, `buffer_owner.h` | `CameraLOD`; an unused class of the event system. The unit `resources` includes them first: the order of its vtables is that of the class definitions |
| `game/model.h`, `lodbounds.h`, `animation.h` | `Instance`, `Model`, `Skeleton`, `RenderEffect`; `Instance::UpdateBounds`; animation players |
| `game/gfx.h`, `texture.h`, `light.h`, `water.h` | render state and settings, frame hooks, motion blur; textures and materials; lights, shadows, lens flares; water and leaves |
| `game/gx.h` | constants, display lists and vertex descriptions of the graphics library |
| `game/signal.h`, `offset.h` | `WaterSignal`, waves over time; `OFF`, for members that their class does not declare yet |
| `game/random.h` | `Random`, a generator, and `gRandom`, the one that most of the game uses |
| `game/scene.h` | `SceneMgr`, `SceneNode`, `RenderStats`, `PooledFrustum`; needs `camera.h` and `gfx.h` |
| `game/particle.h`, `effect.h` | particles, emitters, forces; sprites, swooshes, tire tracks, decals, ground shadows |
| `game/screen_ripples.h`, `impact.h` | the full screen ripple effect; listeners for the impacts of rigid bodies, `CollPartRecord` |
| `game/water_waves.h` | what disturbs a water pool: floaters and wave generators |
| `game/text.h`, `widgets.h` | `MenuItem`, `TextItem`, fonts; window frames, button hints, scroll bars |
| `game/text_menu.h`, `menu_panels.h` | `EzNode` and the text menus; the panels and lists of the graphical menus |
| `game/menu_screens.h`, `main_menu.h` | the main menu, the screens of the memory card and the states that run them; the entries of the main menu |
| `game/menu.h`, `dinky_hud.h` | the menus of a level and the on-screen display; the display of the Dinky games |
| `game/sound.h` | `CSoundMgr`, streams, voices, environment sounds, `AvatarVoice` |
| `game/sound_occlusion.h` | the occlusion of sounds; apart from `sound.h` because of the order of two vtables |
| `game/path.h`, `files.h`, `byte_order.h` | splines and paths; archives, level databases, partitions, level settings; byte swapping |
| `game/world.h`, `game_mgr.h`, `engine.h` | `CWorld`; `CGameMgr`; `Clock`, input, `CEngine`, `AppState` |
| `game/level.h`, `level_script.h`, `save.h`, `memory_card.h` | `LevelInfo`, hints, `CutscenePlayer`; `LevelScript`; persistent values and the save game; the memory card |
| `game/cutscene.h`, `cutscene_tables.h` | the commands of a cutscene script; its words |

`game/inline/script_args.h` pops and pushes the arguments of script functions; `mover.h`, `simple.h` and `texture_anim.h` beside it are the small helpers of `CMover`, `CSimple`
and `TextureAnim`; `clock.h` has `Clock::Tick`, which reads the render settings. Members that a unit calls although they are inline (`CMover::GetIgnoreGroundCol`, `CSimple::HasTarget`) are called by their C names from `functions.h`.

`game/data/built_in_files.h` has the types of the files that are part of the program: the font of the first messages and the pictures of the save file.
Their bytes are game data and not in the repository: the build extracts them from main.dol (`extract` in `config.yml`) to `build/G2FE78/include/game/data/*.inc`,
which `src/game/world/game_mgr.cpp` includes. Treat any other file found in the program alike. Tables that the programmers wrote stay in the sources.

`game/inline/*.h` hold the inline functions with strings, and those that only some units have: the compiler writes the strings of an inline function into
every file that sees it. Include them in the units and where a file needs one, never in the headers above.

Some headers are split because one class holds another by value: `CFighter` (`fighter.h`) holds a `WeaponInventory`, `CMissile` holds a
`BallisticPath` (`floater.h`). To avoid cycles, `weapons.h` must not include `floater.h`, `actor.h` must not include `rigid_body.h`,
`avatar_modes.h` must not include `devices.h`, and `model.h` must not include `gfx.h`.

## Units

The game was built from 35 large source files. `src/game/units/NAME.cpp` stands for one of them: it includes the headers with the strings that the file begins with, and then our
files, its parts, in the order of their addresses. `config/G2FE78/units.tsv` has the places of the units in retail.
The names of the units and the division into parts are ours.

- All units are converted: `splits.txt` has an entry for the unit, not for its parts. A unit is one object that owns all its data. No data object is cut
  from main.dol any more, only the built-in files above and Bink's logo movie come from there.
- Units are compiled with `-fno-weak`, which puts vtables and copies of inline functions where retail has them.
- `tools/sn_sda.py --unit` does what SN's linker did: it keeps the first copy of a function, drops functions that nothing uses but not their constants, refers to the first copy of a
  vtable, and starts `.sdata` at a multiple of 8. Functions named `Dropped` stand for such lost functions: their constants are retail's, their code is a guess.
- Variables that no code uses are named `sUnused...`, `gUnused...` or `kUnused...`. If one lies between two units, its owner is a guess and the comment says so.
  Do not define a variable for up to 7 zero bytes behind the `.sdata` of a unit: that is alignment.
- Static members of classes without an initial value are common variables. SN's linker put those of all units behind the other data: `src/libsn/commons.cpp`.

`python3 tools/match/unit.py NAME` compares a unit with retail without a link, converted or not: the functions that differ, then for each section what is missing and which function
uses it. `--diff FUNCTION` shows instructions, `--uses START END` who uses a stretch of data, `--convert` writes a changed set of sections or names into the configuration.
Tests: `python3 -m unittest tests.test_units`.

### Working on a unit

1. Edit a part, a header or the unit file.
2. `unit.py NAME`: every function and every section must be equal. A new or changed constant, string, inline function or `static` moves other things of the unit,
   so look at all of the output. After a change to a shared header look at every unit that includes it, or go to step 3.
3. `python3 configure.py && ninja` ends with the SHA-1 check of the whole program.
4. For a new name change the sources, the headers, `symbols.txt`, `cxx_names.tsv` (the compiler's name of a method, left column) and `docs/names.tsv`. The spelling
   of a global can change the order in which addresses are loaded: build after each few renames, and take another spelling if the code changes.

## Names

- `Actor__Name`, `Sfx__Name`, `Camera__Name`: functions the scripts call. The part after `__` is the name under which the game registers them.
- Fields bound to a tuning variable have the registered name (`EmptyMass`, `buddy_push_force`). So have level settings, or they give it in the comment.
- `CActor`, `CProtagonist`, `CSimple`, `CFloater`, `CMover`, `CFighter`, `CTriggerBox`, `CVolTrigger`, `CPickup`, `CPlant`, `CExploder` and
  `ts_Actor` are printed by the game with their sizes (`CGameMgr__ctor`). Some other classes have a `C` by analogy with a type string
  (`CStageEntity`, `CWeapon`, `CMissile`). The line above a class says which it is; "descriptive" means that the name is ours.
- `unk_1A4`: member at offset 0x1A4 with no known meaning. `X_v20`: virtual slot 20 with no known meaning; the prefix is the class that
  introduces it. `UnusedSlot`: an empty one that nothing calls. A comment such as `// 0x1C4` is the offset of the member.
- `fn_ADDRESS`, `lbl_ADDRESS`: symbols without a recovered name. Most of those left are strings and constants of the
  functions, which need no name because the source has them in place.
- Known wrong symbol: `gMemoryCard` is the `MemoryCard`, not a graphics object.
- An emitter is held as an id, not a pointer: `ParticleEmitter__Create` returns `index << 16 | serial`. Such members say "id of an Emitter".

## Checking an edit

    python3 tools/match/strict.py FILE [NAME=ADDRESS ...] --quiet --flags="-O2 -ffast-math -I include"

A real class makes g++ names (`__10LinkCamera`, `_._10LinkCamera`, `_vt.10LinkCamera`). strict.py prints them as "assumed" where it cannot
look them up; `config/G2FE78/cxx_names.tsv` maps such a name to the one in symbols.txt.

## Traps

The compiler is GCC 2.95.3. Each of these was seen in its output.

Classes and vtables
- The vtable pointer comes after the members of the first class that has virtuals, not at offset 0. Slot N is at vtable + 8 + 8 * N.
- Defining the first virtual of a class that is not inline emits its vtable, and a copy of every inline member of that class, into that file.
  `-fno-implement-inlines` suppresses the copies.
- Defining a class with virtuals twice crashes the compiler without a message: exit code 0 and an object without symbols. Other errors in a large file can do the same. If the assembler
  gets half a line (`Unrecognised opcode ".s"`), it is the compiler that crashed. `unit.py` finds the two parts that do not go together.
- `~T() asm("name")` makes `delete p` skip the destructor. Use `__asm__(".set _._1T,name");` instead.
- A function declared with `asm("fn_...")` cannot be defined in the same file: the assembler rejects the label.
- Retail inlines the destructors of `RenderEffect`, `RenderBounds` and `DinkyHudElement` in derived ones. Write `inline RenderEffect::~RenderEffect() {}` in the source file
  before the first of them, or include `game/inline/render_effect.h`. `PooledObject` and `Camera` have theirs in the class.
- Functor templates: write `extern template struct FunctorA<Owner>;` before the first use, or the vtable is emitted there.
  Bind functors in the member initializer list; `Init()` in the constructor body stores in another order.
- `RingRef<T>` and `List<T>` need `T` complete, with its destructor declared, where the holder's destructor is compiled.
- `CActor::pos` and `PathFollower::pos` make `pos` ambiguous in every `CFloater` descendant: write `o->CActor::pos`.

Inlining and copies
- An inline function is only inlined into code that follows it. One defined later in the class becomes a call and an extra copy.
- So if retail calls a small function of which it has a copy at the end of a unit, an inline function in front of it calls it, and the file calls that one (`AvatarInventory__GetAmount`,
  `Sign` in `game/inline/near_zero.h`). A function that only copies call is written after all others (`Wheel::Reset`).
- Destructors, copy constructors and assignments that the compiler makes are not inlined, and their copies stand where the class is defined. Do not write them by hand. An assignment made
  by the compiler copies a member that is a structure of numbers as a block, single numbers one by one (`TextItem::style`).
- A constructor whose argument is a zero from an inline default stores no vtable of the base class, one that sets the member itself does (`FCB_Behavior`).
- `Mtx33 = Mtx33` copies words (`lwz`/`stw`), `Assign()` and `Mat33 =` copy floats (`lfs`/`stfs`). Do not give `Mtx33` a constructor or `operator=`.
- The same holds for constants: an inline member in a header reads an `extern const` from memory, although the unit defines it before the code that calls the member
  (`SampleFormat`, `game/inline/sound_classes.h`).
- A class whose first virtual that is not inline is defined in the unit gets a copy of each inline member there, also of one that is inline everywhere. The linker drops the unused copy, but its
  constants stay in `.rodata`: they say which members a class had and in which order (`FadeOutCurve::IsDone`).
- A constructor stores its vtable before it sets its members. If retail stores a member of the derived class first, there is a class between the two; its own vtable store is dead and leaves no
  trace, nor does its vtable (`TimedCurve` in `game/sound.h`).
- `new (p) T` tests `p` for null only if the placement `operator new` is declared `throw()`.
- Converting a pointer to a second base (`RigidBodyInterface* i = body;`) adds a null test; a reference (`RigidBodyInterface& i = *body;`) does not.
- `memcpy` is declared `(void*, const void*, ...)`: the original sets the varargs flag (`crclr`) before the call.
  A `crclr` before `memset` is an array with an initializer, `U32 sizes[8] = { 0 };` (`SwooshStreak__Create`).
- A top-level `asm` that switches to `.text` must end with `.previous`: the compiler does not notice the switch and would write the next constants into `.text`.
- What the loop optimiser moves out of a loop depends on the number of instructions in the loop and on the distance between the first and the last use of a value, in which each inline
  function that the value passes through counts (`CQueryXZ::SetTop`). Dead branches count too: `OctreeCell() : OctreeBranch(0)` gives other code than clearing the cell directly.

Order and constants
- A float constant in an inline function takes a number from the compiler's label counter, even if the function is never used. The numbers
  decide the order in which some constant addresses are loaded. One more such constant in `math/vec.h` broke `SwooshStreak__Advance`; it failed at 4 of
  the 130 counts tried. After adding an inline with a constant to a shared header, or moving functions into another file, compare every
  function again. If only two `lis` instructions are swapped, this is the likely cause.
- So a new inline member with a float constant does not belong into the body of a class in a shared header: `CActor::Stop`, with the 0 of `Zero()`, broke `JujuGauge__Create` in another unit. Declare it
  in the class and define it in `game/inline/`. It must stay a member: the constants of unused inline members are written if the unit writes the vtable of the class, those of free functions are not.
- A destructor stores the vtable of its class if it is written down, even with an empty body. If retail's does not, the vtable belongs to a member (`CActorMgr::nodes`) or the destructor is implicit.
- Variables without a constructor lie in `.bss` and `.sbss` in the order of their first declarations: an `extern` in a header counts, the place of the
  definition does not. `game/inline/renderer_variables.h` declares those of `models` before all other headers. Variables with a constructor lie in the
  order of their definitions.
- The vtables and the copies of inline members follow the order of the classes: the vtable of the class defined last comes first, the members of the class
  defined first come first. Include the headers of a unit in the order that gives retail's (`src/game/units/models.cpp`).
- A constant stands in the pool where the source reads it first. `const float top = 0.04f;` in a function puts it there, although the code that loads
  it comes with its use.
- `!(a <= b)` and `a > b` give the same code with `-ffast-math`: rewriting 927 such compares in 400 files changed nothing.
