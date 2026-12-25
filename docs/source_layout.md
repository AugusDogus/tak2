# Source layout

Shared headers for the game sources: `include/math` (vectors, matrices, shapes) and `include/game` (classes of the game).
Every class has one definition, apart from the old headers named below. All headers compile together, in any order and each one alone, and none of them
emits code or data. The layout of a class is checked where it is defined with `SIZE_CHECK` and `OFFSET_CHECK` (`game/check.h`).

## Headers

| Header | Contents |
| --- | --- |
| `math/vec.h` | `Vec2f`, `Vec3f`, `Vec4f`, `Mtx33` (declarations of its members) |
| `math/mtx.h`, `math/quat.h`, `math/color.h` | `Mat33`, `Mtx44`, the members of `Mtx33`; `Quat`; `Color`, `ColorArgb`, `ColorF` |
| `math/geom.h` | the angle constants; scalar and vector helpers, `Aabb`, `RectXZ`, `Sphere`, `Plane`, `Segment` |
| `math/mtx_times.h` | `Mtx44::Times`, for the files that need it |
| `math/clip_rect.h` | `ClipRect`, which cuts segments |
| `math/plain_calls.h` | makes `sinf`, `cosf`, `sqrtf`, `strcpy` ordinary calls; include it first |
| `game/heap.h`, `array.h`, `ring.h`, `list.h`, `pool.h` | heap blocks, `RuntimeInfo`; `Array`, `RingRef`, `List`, `IntrusiveList`, `SList`, `Task`; `NodePool`, `MarkPool`, `PoolMark`, `PooledObject` |
| `game/string.h`, `flags.h`, `functor.h` | `EzString`, `ToLower`; `Flags`, `Bits`, `Id16`; callbacks and `LazyValue` |
| `game/script.h`, `events.h`, `variables.h` | script threads and `ts_Actor`; class ids, `EventHandler`; console and tuning variables |
| `game/entity.h`, `collision.h`, `query.h` | `CStageEntity`; shapes, pairs, contacts, zones, surfaces, `CStageStatic`, `CStageTerrain`; the `CQuery` classes, `CCollisionMgr`, `RayHit` |
| `game/spatial_tree.h`, `terrain_walk.h` | inline steps of the quadtree of the entities; walks over the triangles of the terrain |
| `game/record_table.h` | templates of the surface record tables |
| `game/actor.h`, `actor_mgr.h`, `actor_types.h` | `CActor`, `CProtagonist`, `ActorList`; `CActorMgr`; the table of actor types |
| `game/simple.h`, `floater.h` | `CSimple`; `PathFollower`, `CFloater`, `CMover`, `CFighter`, `CEnemy` |
| `game/enemy.h` | states, weapons and pieces of `CEnemy`, `EnemyGroup`, helpers of the files about enemies |
| `game/rigid_body.h`, `vehicle.h`, `chain.h` | `CRigidBody`, `ProtagonistGroup`; wheels and axles; bone chains, ropes, cloth |
| `game/weapons.h`, `missile.h` | weapon definitions, `Weapon`, `WeaponInventory`; `CWeapon`, `CMissile` |
| `game/devices.h`, `pickups.h`, `floating_body.h` | teeters, trampolines, triggers, plants, `CCatapult`; `CPickup`, `CExploder`; `FloatingBody` |
| `game/avatar.h`, `avatar_modes.h` | `CAvatar`, its inventory and tuning; its modes and states |
| `game/snowboard.h` | tricks, rail states, animations and sounds of the snowboard ride |
| `game/camera.h` | cameras, `CCameraMgr`, `View`, `Frustum`, `Scene`, `CameraLOD` |
| `game/model.h`, `lodbounds.h`, `animation.h` | `Instance`, `Model`, `Skeleton`, `RenderEffect`; `Instance::UpdateBounds`; animation players |
| `game/gfx.h`, `texture.h`, `light.h`, `water.h` | render state and settings, frame hooks, motion blur; textures and materials; lights, shadows, lens flares; water and leaves |
| `game/gx.h` | constants, display lists and vertex descriptions of the graphics library |
| `game/scene.h` | `SceneMgr`, `SceneNode`, `RenderStats`, `PooledFrustum`; needs `camera.h` and `gfx.h` |
| `game/scene.h` | `SceneMgr`, `SceneNode`, `RenderStats`, `PooledFrustum`; needs `camera.h` and `gfx.h` |
| `game/particle.h`, `effect.h` | particles, emitters, forces; sprites, swooshes, tire tracks, decals, ground shadows, napalm |
| `game/screen_ripples.h`, `impact.h` | the full screen ripple effect; listeners for the impacts of rigid bodies |
| `game/text.h`, `menu.h`, `main_menu.h` | `MenuItem`, `TextItem`, fonts; menus and the on-screen display; the entries of the main menu |
| `game/sound.h` | `CSoundMgr`, streams, voices, environment sounds, `AvatarVoice` |
| `game/path.h`, `files.h`, `byte_order.h`, `box.h` | splines and paths; archives, level databases, partitions, level settings; byte swapping; corners and edges of a box |
| `game/world.h`, `engine.h`, `level.h`, `save.h` | `CWorld`, `CGameMgr`; `Clock`, input, `CEngine`; `LevelInfo`, hints, `CutscenePlayer`; the memory card |
| `game/cutscene.h` | the commands of a cutscene script |

`vtab.h` (dummy virtual slots) describes a class in private terms: do not use them in new code.

Some headers are split because one class holds another by value: `CFighter` (`floater.h`) holds a `WeaponInventory`, `CMissile` holds a
`BallisticPath` (`floater.h`). To avoid cycles, `weapons.h` must not include `floater.h`, `actor.h` must not include `rigid_body.h`,
`avatar_modes.h` must not include `devices.h`, and `model.h` must not include `gfx.h`.

## Names

- `Actor__Name`, `Sfx__Name`, `Camera__Name`: functions the scripts call. The part after `__` is the name under which the game registers them.
- Fields bound to a tuning variable have the registered name (`EmptyMass`, `buddy_push_force`). So have level settings, or they give it in the comment.
- `CActor`, `CProtagonist`, `CSimple`, `CFloater`, `CMover`, `CFighter`, `CTriggerBox`, `CVolTrigger`, `CPickup`, `CPlant`, `CExploder` and
  `ts_Actor` are printed by the game with their sizes (`fn_80052B88`). Some other classes have a `C` by analogy with a type string
  (`CStageEntity`, `CWeapon`, `CMissile`). The line above a class says which it is; "descriptive" means that the name is ours.
- `unk_1A4`: member at offset 0x1A4 with no known meaning. `Simple_v45`, `AvatarMode_v04`: virtual slot with no known meaning; the number
  is the slot, the prefix the class that introduces it. A comment such as `// 0x1C4` is the offset of the member.
- `fn_ADDRESS`, `lbl_ADDRESS`: symbols without a recovered name. A few headers give such a constant a readable name with a `#define`
  (`kRayNearest`, `kLayer02000000`); drop it when the symbol is renamed.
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
- Defining a class with virtuals twice crashes the compiler without a message: exit code 0 and an object without symbols.
- `~T() asm("name")` makes `delete p` skip the destructor. Use `__asm__(".set _._1T,name");` instead.
- A function declared with `asm("fn_...")` cannot be defined in the same file: the assembler rejects the label.
- Retail inlines `PooledObject::~PooledObject` in derived destructors. Write `inline PooledObject::~PooledObject() {}` in the source file
  before the first of them. `RenderEffect`, `RenderBounds`, `Camera` and `DinkyHudElement` need the same.
- Functor templates: write `extern template struct FunctorA<Owner>;` before the first use, or the vtable is emitted there.
  Bind functors in the member initializer list; `Init()` in the constructor body stores in another order.
- `RingRef<T>` and `List<T>` need `T` complete, with its destructor declared, where the holder's destructor is compiled.
- `CActor::pos` and `PathFollower::pos` make `pos` ambiguous in every `CFloater` descendant: write `o->CActor::pos`.

Inlining and copies
- An inline function is only inlined into code that follows it. One defined later in the class becomes a call and an extra copy.
- `Mtx33 = Mtx33` copies words (`lwz`/`stw`), `Assign()` and `Mat33 =` copy floats (`lfs`/`stfs`). Do not give `Mtx33` a constructor or `operator=`.
- `new (p) T` tests `p` for null only if the placement `operator new` is declared `throw()`.
- Converting a pointer to a second base (`RigidBodyInterface* i = body;`) adds a null test; a reference (`RigidBodyInterface& i = *body;`) does not.
- `memcpy` is declared `(void*, const void*, ...)`: the original sets the varargs flag (`crclr`) before the call.

Order and constants
- A float constant in an inline function takes a number from the compiler's label counter, even if the function is never used. The numbers
  decide the order in which some constant addresses are loaded. One more such constant in `math/vec.h` broke `SwooshStreak__Advance`; it failed at 4 of
  the 130 counts tried. After adding an inline with a constant to a shared header, or moving functions into another file, compare every
  function again. If only two `lis` instructions are swapped, this is the likely cause.
- `!(a <= b)` and `a > b` give the same code with `-ffast-math`: rewriting 927 such compares in 400 files changed nothing.
