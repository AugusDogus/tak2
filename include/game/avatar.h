#ifndef GAME_AVATAR_H
#define GAME_AVATAR_H
// CAvatar and its parts. The modes and states are in game/avatar_modes.h.
#include "port/types.h"
#include "math/vec.h"
#include "math/geom.h"
#include "game/check.h"
#include "game/actor.h"
#include "game/array.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/events.h"
#include "game/functor.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/surface_pairs.h"
#include "game/surface_types.h"
#include "game/text.h"
#include "game/water.h"
#include "game/water_waves.h"
#include "game/weapons.h"

class CAvatar;
class CCameraMgr;
struct ControllerMap;
struct GroundDecalSet;
class TireTrack;
struct BoneChainSet;
struct SurfaceTypeTable;
struct ts_Actor;

// The pad of the avatar (descriptive name).
struct AvatarInput {
    GP(AvatarInputMap) map;                 // of the state that runs, null: no input
    GP(ControllerMap) pad;                  // 0x04
    S32 enabled;                            // 0x08, 0: the stick handler gets zeros, buttons are ignored
    S32 cameraEnabled;                      // 0x0C, the same for the C stick (Camera__EnableCamInput)
    S32 owned;                              // 0x10, deleted with the avatar
};
SIZE_CHECK(AvatarInput, 0x14);
OFFSET_CHECK(AvatarInput, owned, 0x10);

// Room that the body needs around the position of the avatar.
struct AvatarBodyExtents {
    F32 halfWidth;
    F32 front;
    F32 back;                               // 0x08, negative
    F32 top;
    F32 bottom;                             // 0x10
};
SIZE_CHECK(AvatarBodyExtents, 0x14);

// Settings of the avatar and the size of its body (descriptive name). The names in capitals or with a prefix are those of
// the settings.
struct AvatarTuning {
    GP(char) fileName;                  // of the variable file
    S32 UseCollision;                   // 0x4
    AvatarBodyExtents minCollision;     // 0x8, MinCollisionHalfWidth, Front, Back, Top, Bottom
    AvatarBodyExtents minCollisionNow;  // 0x1C
    GP(AvatarBodyExtents) minExtents;   // 0x30, the smallest box in use
    AvatarBodyExtents collision;        // 0x34, CollisionHalfWidth, Front, Back, Top, Bottom
    AvatarBodyExtents collisionNow;     // 0x48
    AvatarBodyExtents collisionGoal;    // 0x5C, collisionNow moves toward it
    F32 collisionBlend;                 // 0x70, share of the way in one frame, 0 for none
    GP(AvatarBodyExtents) extents;      // 0x74, the box in use
    EventFunctor<AvatarTuning> updateCollision; // 0x78, for the scripts
    GP(CAvatar) avatar;                 // 0x88
    char CollisionSurface[20];          // 0x8C
    S32 collisionSurfaceId;             // 0xA0
    GP(S32) surfaceId;                  // 0xA4
    F32 Gravity;                        // 0xA8
    F32 Mass;                           // 0xAC
    F32 BlendRatio;                     // 0xB0
    F32 jujuJumpCost;                   // 0xB4
    F32 jujuDoubleJumpCost;             // 0xB8
    F32 jujuMidAirDashCost;             // 0xBC
    F32 jujuMoveCostPerSecond;          // 0xC0
    F32 jujuReplenishAmountPerSecond;   // 0xC4
    F32 jujuAnimalGuiseCost;            // 0xC8
    F32 jujuChargeThwarkSwingCost;      // 0xCC
    F32 jujuChargeThwarkThrowCost;      // 0xD0
    F32 jujuKungLaoCost;                // 0xD4
    F32 jujuBolaThrowCost;              // 0xD8
    F32 jujuRollUppercutCost;           // 0xDC
    F32 jujuJumpRollCost;               // 0xE0
    F32 jujuThwarkSwingCost;            // 0xE4
    F32 jujuLightningCost;              // 0xE8
    F32 jujuGroundPoundCost;            // 0xEC
    F32 SpiritJaguarAttackCost;         // 0xF0
    F32 SpiritPiranhaAttackCost;        // 0xF4
    F32 SpiritEagleAttackCost;          // 0xF8
    F32 SpiritDragonAttackCost;         // 0xFC

    AvatarTuning();                                     // 0x8011C8FC
    ~AvatarTuning();                                    // 0x8011C9EC
    void UpdateCollision() asm("UpdateCollision_8011D3C0");

    void MinBounds(Vec3f& lo, Vec3f& hi) const
    {
        lo.Set(-minExtents->halfWidth, minExtents->bottom, minExtents->back);
        hi.Set(minExtents->halfWidth, minExtents->top, minExtents->front);
    }
    void Bounds(Vec3f& lo, Vec3f& hi) const
    {
        lo.Set(-extents->halfWidth, extents->bottom, extents->back);
        hi.Set(extents->halfWidth, extents->top, extents->front);
    }
};
SIZE_CHECK(AvatarTuning, 0x100);

// Items of the avatar: what it holds, wears and collects (descriptive names). 1, 2 and 7 have no known meaning.
enum AvatarItem {
    AVATAR_ITEM_NONE = 0,
    AVATAR_ITEM_FEATHERS = 3,
    AVATAR_ITEM_TIKI = 4,                   // carried, like the sun sprite, the magic sphere and the bola head
    AVATAR_ITEM_THWARK = 5,
    AVATAR_ITEM_BOLAS = 6,
    AVATAR_ITEM_SUN_SPRITE = 8,
    AVATAR_ITEM_BEAR = 9,                   // forms, 9 to 12 cost juju
    AVATAR_ITEM_SQUIRREL = 10,
    AVATAR_ITEM_FROG = 11,
    AVATAR_ITEM_BOAR = 12,
    AVATAR_ITEM_MAGIC_SPHERE = 13,
    AVATAR_ITEM_CHICKEN_SUIT = 14,
    AVATAR_ITEM_ALCHEMY_ANIMAL = 15,        // ingredients
    AVATAR_ITEM_ALCHEMY_MINERAL = 16,
    AVATAR_ITEM_ALCHEMY_VEGETABLE = 17,
    AVATAR_ITEM_SCROLLS_A = 18,             // recipes: a flag for each scroll, 0 to 31
    AVATAR_ITEM_SCROLLS_B = 19,             // 32 and up
    AVATAR_ITEM_JUJU = 20,                  // the amount is the juju power, at most 2000
    AVATAR_ITEM_BOLA_HEAD = 21,
    AVATAR_ITEM_RIFT_PIECE = 22,
    AVATAR_ITEM_GUARDIAN = 23,
    AVATAR_ITEM_LOK = 24,
    AVATAR_ITEM_JIBOLBA = 25,
    AVATAR_ITEM_DEAD_JUJU = 26,
    AVATAR_ITEM_TLALOC = 27,
    AVATAR_ITEM_CLAWS = 28,
    AVATAR_ITEM_MANA_MANIA = 29,            // the amount is the time left with unlimited juju, in seconds
    AVATAR_ITEM_COUNT = 30
};

// AvatarItemDef::flags
enum AvatarItemFlags {
    AVATAR_ITEM_IN_HAND = 0x1,
    AVATAR_ITEM_KEEP = 0x2,                 // goes back to its slot when it is put away
    AVATAR_ITEM_STAYS_CARRIED = 0x4,        // the pickup is only hidden while the item is in the hand; no item has it
    AVATAR_ITEM_SHOW = 0x10,                // shown in the HUD
    AVATAR_ITEM_THROWN = 0x20,              // leaves the hand as a missile
    AVATAR_ITEM_RELEASED = 0x40,            // leaves the hand as the pickup, which shows up again there
    AVATAR_ITEM_NOT_IN_WATER = 0x80,        // put away when the avatar starts to swim
    AVATAR_ITEM_GUISE = 0x100,
    AVATAR_ITEM_USE_AT_ONCE = 0x200,        // with IN_HAND or GUISE: when it is picked up
    AVATAR_ITEM_TIMED = 0x400,              // a guise for 5 seconds
    AVATAR_ITEM_ON_WHEEL = 0x1000,          // can be selected
    AVATAR_ITEM_LIMITED = 0x2000,           // no more than the maximum
    AVATAR_ITEM_SPECIAL = 0x4000,           // sets CPickup::unk_63C of the pickup
    AVATAR_ITEM_USED_BY_SHOT = 0x8000       // the shot empties the hand
};

// What an item is, table kAvatarItemDefs.
struct AvatarItemDef {
    U32 flags;
    S32 icon;
    char pickupSound[50];                   // 0x08
    char useSound[50];                      // 0x3A
    char pickupEffect[50];                  // 0x6C
    char useEffect[50];                     // 0x9E
};
SIZE_CHECK(AvatarItemDef, 0xD0);
OFFSET_CHECK(AvatarItemDef, useEffect, 0x9E);

struct AvatarItemSlot {
    F32 amount;
    U32 flags;                              // variants that were collected
    F32 max;
};
SIZE_CHECK(AvatarItemSlot, 0xC);

// Item of the wheel. The first item of a row stands for none.
struct AvatarWheelItem {
    U32 flags;                              // AvatarItemFlags
    S32 icon;                               // -1 for none
    F32 cost;                               // in juju, shown next to the icon
};
SIZE_CHECK(AvatarWheelItem, 0xC);
enum { AVATAR_WHEEL_A_COUNT = 1, AVATAR_WHEEL_B_COUNT = 2 };

// The items of the avatar (descriptive name, the scripts call it Inventory). The vtable is 0x8036E050.
struct AvatarInventory {
    S32 endlessJuju;
    S32 pending;                        // 0x4, item to show in the HUD, 0 for none
    S32 shown;                          // 0x8, item that the HUD shows
    F32 shownAmount;                    // 0xC
    F32 showTime;                       // 0x10, seconds left
    F32 guiseTime;                      // 0x14, seconds until a timed guise ends
    AvatarItemSlot slots[AVATAR_ITEM_COUNT];    // 0x18
    AvatarItemSlot rowA[AVATAR_WHEEL_A_COUNT];  // 0x180, items of the wheel
    AvatarItemSlot rowB[AVATAR_WHEEL_B_COUNT];  // 0x18C
    GP(const AvatarItemDef) defs;             // 0x1A4
    GP(const AvatarWheelItem) wheelA;         // 0x1A8, tables of the two rows of the item wheel
    GP(const AvatarWheelItem) wheelB;         // 0x1AC
    S32 handItem;                       // 0x1B0, Avatar__CheckForInventoryHandItem
    U32 handFlags;                      // 0x1B4
    S32 guise;                          // 0x1B8, item, Avatar__IsCurrentGuise
    U32 guiseFlags;                     // 0x1BC
    S32 itemToPlace;                    // 0x1C0, what ShowPlaceObject takes into the hand at a shrine
    S32 lastWeaponItem;                 // 0x1C4, the last of thwark, bolas and claws in the hand
    S32 selectedA;                      // 0x1C8, in the wheel
    S32 selectedB;                      // 0x1CC
    S32 nextA;                          // 0x1D0
    S32 nextB;                          // 0x1D4
    F32 nextTimeA;                      // 0x1D8
    F32 nextTimeB;                      // 0x1DC
    S32 useRowB;                        // 0x1E0
    S32 unk_1E4;
    S32 unk_1E8;
    char unk_1EC[0xC];
    GP(char) marker;                    // 0x1F8, effect above the head
    Vec3f markerPos;                    // 0x1FC
    S32 levelGuise;                     // 0x208, form for a whole level: it costs no juju
    U32 markerBlink;                    // 0x20C
    S32 alchemyHintShown;               // 0x210
    S32 scrollHintShown;                // 0x214
    S32 powersAllowed;                  // 0x218, off in levels without the HUD
    GP(CAvatar) avatar;                 // 0x21C
    // vtable pointer at 0x220

    AvatarInventory();                                  // 0x8011A688, the destructor AvatarInventory__dtor is not virtual
    virtual int GetSaveSize();                                              // slot 0, 0x8011C6E4
    virtual void Save(void* data, int save);                                // slot 1, 0x8011C704

    // Is the item in the hand or worn, or is some of it left?
    int Has(int item)
    {
        int has = 0;
        if (handItem == item || guise == item || !(slots[item].amount <= 0.0f)) has = 1;
        return has;
    }
    float JujuShare(float max) { return slots[AVATAR_ITEM_JUJU].amount / max; }
};
SIZE_CHECK(AvatarInventory, 0x224);
OFFSET_CHECK(AvatarInventory, rowB, 0x18C);
OFFSET_CHECK(AvatarInventory, marker, 0x1F8);

// The weapons of the avatar and the shot that is prepared (descriptive name). The handlers are registered with the scripts.
struct AvatarWeapons {
    EventFunctor<AvatarWeapons> onNewWeapon;
    EventFunctor<AvatarWeapons> onWeaponHide; // 0x10
    EventFunctor<AvatarWeapons> onWeaponShow; // 0x20
    EventFunctor<AvatarWeapons> onWeaponLaunch; // 0x30
    EventFunctor<AvatarWeapons> onWeaponEnableCollision; // 0x40
    WeaponInventory inventory;          // 0x50
    char unk_200[0x1A4];
    S32 hand;                           // 0x3A4, Avatar__WeaponHand
    Vec3f shotDirection;                // 0x3A8, Avatar__SetWeaponShotDirToBone
    F32 scale;                          // 0x3B4
    S32 hit;                            // 0x3B8, result of the last test of the weapon
    S32 hitsEnabled;                    // 0x3BC, always 1
    S32 launch;                         // 0x3C0, launch in this frame
    S32 hasTarget;                      // 0x3C4
    Vec3f target;                       // 0x3C8, Avatar__LaunchWeaponAtTarget
    S32 collisionEnabled;               // 0x3D4
    RingRef<CActor> hitActors;          // 0x3D8, hit by the current swing
    GP(CAvatar) avatar;                 // 0x3E0

    AvatarWeapons(CAvatar* avatar);                     // 0x8011D7C0
    ~AvatarWeapons();                                   // 0x80182AD8
    void NewWeapon() asm("NewWeapon");
    void WeaponHide() asm("WeaponHide");
    void WeaponShow() asm("WeaponShow");
    void WeaponLaunch() asm("WeaponLaunch");
    void WeaponEnableCollision() asm("WeaponEnableCollision");
};
SIZE_CHECK(AvatarWeapons, 0x3E4);
OFFSET_CHECK(AvatarWeapons, hand, 0x3A4);

// Models of the avatar, the order of table 0x80376308 with the original names.
enum AvatarGuise {
    GUISE_NONE = 0,
    GUISE_CHICKEN_SUIT = 1,
    GUISE_FISH = 2,
    GUISE_GREMLIN = 3,
    GUISE_DANCE = 4,
    GUISE_CHICKEN = 5,
    GUISE_RHINO = 6,
    GUISE_SHEEP = 7,
    GUISE_BEAR = 8,
    GUISE_SQUIRREL = 9,
    GUISE_FROG = 10,
    GUISE_BOAR = 11,
    GUISE_GUARDIAN = 12,
    GUISE_TLALOC = 13,
    GUISE_LOK = 14,
    GUISE_DEAD_JUJU = 15,
    GUISE_JIBOLBA = 16,
    GUISE_COUNT = 17
};

struct AvatarGuiseModel {
    S32 loaded;
    GP(ts_Actor) model;                     // 0x04
    GP(BoneChainSet) chains;                // 0x08
};
SIZE_CHECK(AvatarGuiseModel, 0xC);

// The models of the avatar, loaded when they are first used (descriptive name).
struct AvatarGuises {
    GP(CAvatar) avatar;
    GP(char) directory;                 // 0x4
    AvatarGuiseModel models[17];        // 0x8
    S32 current;                        // 0xD4, AvatarGuise
    S32 recent[17];                     // 0xD8, last used first, ends with GUISE_COUNT

    AvatarGuises(CAvatar* avatar);                      // 0x80119EF4
    ~AvatarGuises();                                    // 0x80119F44
};
SIZE_CHECK(AvatarGuises, 0x11C);

// Camera distances for the glide, set by a script (Avatar__SetGlideCameraParms).
struct AvatarCameraOverride {
    F32 back;                               // negative
    F32 height;
    F32 focalHeight;
    GP(void) owner;                         // 0x0C, the script
};
SIZE_CHECK(AvatarCameraOverride, 0x10);

// The values of CAvatar from isOnGround to waterFlow, as an array.
enum AvatarValueId {
    AVATAR_VALUE_ON_GROUND = 0,
    AVATAR_VALUE_GROUND_HIT = 1,
    AVATAR_VALUE_FLOOR = 2,
    AVATAR_VALUE_CEILING = 3,
    AVATAR_VALUE_IN_WATER = 4,
    AVATAR_VALUE_WATER = 5,
    AVATAR_VALUE_MOUNT = 7,
    AVATAR_VALUE_CONTROL = 9,
    AVATAR_VALUE_GOAL = 10,
    AVATAR_VALUE_UPDRAFT = 12,
    AVATAR_VALUE_COUNT = 19
};
struct AvatarValueTable {
    GP(LazyValueBase) all[AVATAR_VALUE_COUNT];

    void Get(int i, void* out) { all[i]->Get(out); }
};

// Id of an Emitter or handle of a sound, 0 for none.
struct AvatarEffectId {
    S32 id;

    AvatarEffectId() { id = 0; }
};

// Third base of CAvatar: what a water pool asks of something that makes wakes.
typedef WaterPoolFloater AvatarInterface;

// CAvatar::heldWeapon (descriptive names).
enum AvatarHeldWeapon {
    AVATAR_HOLDS_NOTHING = -1,
    AVATAR_HOLDS_THWARK = 0,
    AVATAR_HOLDS_BOLAS = 1,
    AVATAR_HOLDS_ACORNS = 2,                // the squirrel
    AVATAR_HOLDS_FIREBALL_B = 3,            // caught by the guardian
    AVATAR_HOLDS_FIREBALL_C = 4,
    AVATAR_HOLDS_FIREBALL_D = 5
};

// CAvatar::healthState (descriptive names).
enum AvatarHealthState {
    AVATAR_HEALTH_FULL = 0,
    AVATAR_HEALTH_GOOD = 1,                 // above 0.2
    AVATAR_HEALTH_LOW = 2,
    AVATAR_HEALTH_DEAD = 3
};

// CAvatar::avatarFlags
enum AvatarFlags {
    AVATAR_IGNORE_ATTACK = 0x1              // after a catapult: the attack buttons do nothing until one is released
};

// The avatar, Tak (type string "Avatar", the C is by analogy). Everything it can do is in its modes.
class CAvatar : public CProtagonist, public ActorInterface, public EventHandler, public AvatarInterface {
public:
    GFN(int, remapAnimation, (int animation)); // 0x1CC, of the guise: its number for an animation, -1 for none
    Vec3f camTarget;                    // 0x1D0, SetCamTarget, world space
    U32 tripFlags;                      // 0x1DC, bit 0 is cleared by ClearTripTriggerFlag
    U32 hitFlags;                       // 0x1E0, Avatar__SetHitFlags
    F32 unk_1E4;
    S32 useEvent;                       // 0x1E8, Avatar__SetUseEvent
    char unk_1EC[0x14];
    GP(GroundDecalSet) footprints;      // 0x200
    S32 leftFootprint;                  // 0x204, decal models
    S32 rightFootprint;                 // 0x208
    S32 unk_20C;
    S32 healthState;                    // 0x210, AvatarHealthState
    S32 noLedgeHang;                    // 0x214, Avatar__SetNoLedgeHang
    U32 avatarFlags;                    // 0x218, AvatarFlags
    F32 health;                         // 0x21C
    F32 maxHealth;                      // 0x220
    F32 invulnerableTime;               // 0x224, seconds left
    S32 formButtonUsed;                 // 0x228, the button changed the form, its next press does nothing
    AvatarTuning tuning;                // 0x22C
    S32 mode;                           // 0x32C, AvatarModeId
    GP(AvatarInput) input;              // 0x330
    Vec3f center;                       // 0x334, of the box, in the space of the avatar
    Vec3f worldCenter;                  // 0x340
    Vec3f feet;                         // 0x34C, world space
    Vec3f feetOffset;                   // 0x358, in the space of the avatar
    S32 forceAnimation;                 // 0x364, run the animation step also if nothing moves
    S32 inWorld;                        // 0x368, the frame is skipped if it is 0
    F32 yaw;                            // 0x36C, Avatar__SetHeading, radians
    F32 stepYaw;                        // 0x370, values at the start of the step
    Vec3f stepPos;                      // 0x374
    Mtx33 stepRot;                      // 0x380
    Vec3f stepVel;                      // 0x3A4
    Vec3f stepAngVel;                   // 0x3B0
    // Values that the modes compute when they are first asked for in a frame. The comment is the type of the value.
    GP(LazyValueBase) isOnGround;       // 0x3BC, S32
    GP(LazyValueBase) groundHit;        // 0x3C0, RayHit
    GP(LazyValueBase) floorHeight;      // 0x3C4, F32
    GP(LazyValueBase) ceilingHeight;    // 0x3C8, F32
    GP(LazyValueBase) inWater;          // 0x3CC, S32
    GP(LazyValueBase) waterHeight;      // 0x3D0, F32
    GP(LazyValueBase) waterMaterial;    // 0x3D4, S32
    GP(LazyValueBase) mount;            // 0x3D8, CActor*, creature or vehicle to ride on
    GP(LazyValueBase) mountShape;       // 0x3DC, void*, its oriented box
    GP(LazyValueBase) control;          // 0x3E0, S32, the player controls the movement
    GP(LazyValueBase) goal;             // 0x3E4, AvatarGoal
    GP(LazyValueBase) noCollide;        // 0x3E8, CActor*, no collision with it until the boxes are apart
    GP(LazyValueBase) updraft;          // 0x3EC, AvatarUpdraft
    GP(LazyValueBase) floatHit;         // 0x3F0, RayHit
    GP(LazyValueBase) riverDistance;    // 0x3F4, F32
    GP(LazyValueBase) squirrelMeter;    // 0x3F8, F32
    GP(LazyValueBase) chickenMeter;     // 0x3FC, F32
    GP(LazyValueBase) unk_400;
    GP(LazyValueBase) waterFlow;        // 0x404, Vec3f
    GP(AvatarState) state;              // 0x408, the state that runs
    GP(AvatarMode) modes[12];           // 0x40C, by AvatarModeId
    AvatarModeBoard boardMode;          // 0x43C
    AvatarModeInteract interactMode;    // 0x1154
    AvatarModeLedge ledgeMode;          // 0x13D8
    AvatarModeRope ropeMode;            // 0x156C
    AvatarModeZipline ziplineMode;      // 0x17C4
    AvatarModeRoam roamMode;            // 0x1938
    AvatarModeUpdraft updraftMode;      // 0x43B4
    AvatarModeSwim swimMode;            // 0x4AD0
    AvatarModeMount mountMode;          // 0x50D4
    AvatarIdleMode mode1;            // 0x5618
    AvatarDeadMode deadMode;         // 0x562C
    AvatarModeFloat floatMode;          // 0x5648
    S32 canLeaveCatapult;               // 0x5BA0, set by event 0xF3
    S32 leaveCatapultHint;              // 0x5BA4, show the hint for it
    GP(CActor) goReceiver;              // 0x5BA8, gets EVENT_GO when the button is pressed, set by event 0x102
    LazyValue<CAvatar, CActor*> noCollideValue; // 0x5BAC, noCollide points here
    GP(CCameraMgr) camera;              // 0x5BC4
    GP(AvatarState) cameraState;        // 0x5BC8, nextCamera is set when this is not the state
    S32 nextCamera;                     // 0x5BCC, camera type, 0 for none
    F32 savedCameraBack;                // 0x5BD0, settings before cameraOverrides
    F32 savedCameraHeight;              // 0x5BD4
    F32 savedCameraFocalHeight;         // 0x5BD8
    S32 cameraOverridden;               // 0x5BDC
    Array<AvatarCameraOverride*> cameraOverrides; // 0x5BE0, the last one is used
    GP(AvatarInventory) inventory;      // 0x5BF8
    AvatarWeapons weapons;              // 0x5BFC
    AvatarGuises guises;                // 0x5FE0
    S32 playerIndex;                    // 0x60FC
    S32 unk_6100;
    S32 powerEffect;                    // 0x6104, id of an Emitter, while a power can be used
    S32 powerSound;                     // 0x6108, loop
    F32 powerSoundVolume;               // 0x610C
    S32 squirrelCounts[15];             // 0x6110
    S32 chickenCounts[15];              // 0x614C
    S32 hotFootEffects[2];              // 0x6188, ids of Emitters
    Vec3f safePos[20];                  // 0x6190, places to return to, the first one is the spawn point
    F32 safeYaw[20];                    // 0x6280
    S32 safeUsed[20];                   // 0x62D0
    S32 restoring;                      // 0x6320, a saved game is read
    U8 thwarkBone;                      // 0x6324, numbers of bones
    U8 bolasBone;                       // 0x6325
    U8 clawsBone;                       // 0x6326
    U8 snowboardBone;                   // 0x6327
    U8 barrelBone;                      // 0x6328
    U8 kayakBone;                       // 0x6329
    U8 dreamshakerBone;                 // 0x632A
    U8 spineBone;                       // 0x632B
    U8 featherBone;                     // 0x632C
    U8 headBone;                        // 0x632D
    U8 rightHandBone;                   // 0x632E
    U8 leftFootBone;                    // 0x632F
    U8 rightFootBone;                   // 0x6330
    char unk_6331[0x3];
    F32 unk_6334;
    F32 unk_6338;
    S32 snowSprayEmitter;               // 0x633C
    S32 turboTrailEmitter;              // 0x6340
    S32 lookOn;                         // 0x6344
    Vec3f look;                         // 0x6348, point in front of the camera
    Vec3f unk_6354;
    GP(TireTrack) snowTrack;            // 0x6360
    GP(CActor) held;                    // 0x6364, for example a sheep
    S32 scriptSound;                    // 0x6368, TempAvatarPlaySfx
    S32 timesAppeared;                  // 0x636C
    F32 stunTime;                       // 0x6370, seconds left
    S32 heldWeapon;                     // 0x6374, AvatarHeldWeapon
    Array<CActor*> nearby;              // 0x6378, everything within 5 units
    U32 nearbyKinds;                    // 0x6390
    AvatarVoice voice;                  // 0x6394
    S32 recentLinesA[9];                // 0x63B0, numbers of the last voice lines, -1 for none
    S32 recentLinesB[24];               // 0x63D4
    S32 recentLinesC[3];                // 0x6434
    S32 recentIdleLines[16];            // 0x6440, PlayIdleVoiceOver
    S32 recentSplatLines[12];           // 0x6480, PlaySplatVoiceOver
    S32 linkCameraRequests;             // 0x64B0, the link camera is used while it is not 0
    S32 cameraRequest;                  // 0x64B4
    F32 targetYaw;                      // 0x64B8, of the object found for an action
    Vec3f targetPos;                    // 0x64BC
    Vec3f transitionGoal;               // 0x64C8, where a move of the interact mode begins
    GP(CActor) nearestPickup;           // 0x64D4, becomes `carried` when the avatar takes it
    GP(CActor) carried;                 // 0x64D8
    GP(CActor) usedDevice;              // 0x64DC, CDevice that was found for an action
    GP(CActor) unk_64E0;
    char unk_64E4[0x4];
    Vec2f unk_64E8;
    Vec3f unk_64F0;
    Vec3f carriedPos;                   // 0x64FC
    S32 hasFeatherColor;                // 0x6508, UnlockableFeatherColor
    S32 hasStrongerMagnet;              // 0x650C, UnlockableStrongerMagnet
    S32 hasParticle;                    // 0x6510, UnlockableParticle
    Vec3f startPos;                     // 0x6514
    F32 startYaw;                       // 0x6520
    S32 powerLevel;                     // 0x6524, of the level, 0 to 8
    AvatarEffectId spiritEmitter;       // 0x6528, effects of a spirit attack
    AvatarEffectId spiritSound;         // 0x652C, loops
    AvatarEffectId spiritRumble;        // 0x6530
    F32 headScale;                      // 0x6534, spring
    F32 headScaleRest;                  // 0x6538
    F32 headScaleSpeed;                 // 0x653C
    F32 magnetTime;                     // 0x6540, seconds for which pickups are drawn in Feather Frenzy
    S32 unk_6544;
    TextItem doorTimerText;             // 0x6548
    F32 unk_6734;
    F32 doorTime;                       // 0x6738, Avatar__StartDoorTimer
    S32 unk_673C;
    S32 doorTimerOn;                    // 0x6740
    GP(CActor) tetherTarget;            // 0x6744, tied to the right hand
    U32 tether;                         // 0x6748, id of a strip effect
    S32 unk_674C;
    GP(CActor) grapnelPost;             // 0x6750
    F32 charge;                         // 0x6754

    CAvatar(AvatarInventory* inventory);                // 0x8010AC24
    virtual CollisionInterface* GetCollisionInterface(CStageEntity* other);       // slot 1, 0x80113E44
    virtual const char* GetTypeName();                                      // slot 4, 0x80118F84
    virtual ~CAvatar();                                                     // slot 6, 0x8010B058
    virtual int CanRemove();                                                // slot 8, 0x80110C38
    virtual Vec3f* GetPosition();                                             // slot 10, 0x80182C50
    virtual void UpdateModel();                                               // slot 12, 0x801133F0
    virtual void PreUpdate();                                               // slot 14, 0x80111C84: input, choice of the mode, state
    virtual void PostUpdate();                                               // slot 16, 0x801126E8
    virtual void OnMoved();                                               // slot 17, 0x80110AD8
    virtual void AdjustInstanceMatrix();                                               // slot 21, 0x801133B8
    virtual int GetSaveSize();                                                // slot 22, 0x80117CD8
    virtual int SaveRestore(void* record, int save);                          // slot 23, 0x80117D68
    virtual void BeginStep(F32 dt);                                   // slot 25, 0x801123F4
    virtual void Move(F32 dt);                                   // slot 26, 0x80112500
    virtual void EndStep(F32 dt);                                   // slot 27, 0x801126A4
    virtual int GetPushHint(CActor* other);                             // slot 29, 0x80113EAC
    virtual int ResolveContactForBoth(CActor* other, Contact* contact, U32* mine, U32* theirs); // slot 30, 0x80113EDC
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 31, 0x80113F14
    virtual int TryGrab(CActor* other, Contact* contact);           // slot 32, 0x8011425C
    virtual void OnTouched(CActor* other, Contact* contact);          // slot 33, 0x80114328
    virtual int HitByWeapon(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 damage, F32 force, char* xf,
        S32* result, int surface);                          // slot 35, 0x80114A08: hit by a weapon, blocked or passed to Damage
    virtual void SetUseVolumes(int use);                                  // slot 37, 0x80182CE0
    virtual void OnParentRemoved(int arg);                                  // slot 43, 0x80114C48
    virtual int Damage(CActor* by, int kind, Vec3f* point, Vec3f* normal, F32 damage, F32 force, char* xf, S32* result,
        int surface);                                       // slot 45, 0x801148DC: arguments of slot 35
    virtual void* GetCollisionShape();                                 // 0x80113EA4
    virtual CActor* GetActor();                                   // 0x80182CA0
    virtual Vec3f WorldToLocalPoint(const Vec3f& point);                   // 0x80114C80
    virtual Vec3f LocalToWorldPoint(const Vec3f& point);                   // 0x80114D28
    virtual Vec3f GetPointVelocity(const Vec3f& point);                   // 0x80114DD0
    virtual Vec3f WorldToLocalDir(const Vec3f& dir);                     // 0x80114EF4
    virtual Vec3f LocalToWorldDir(const Vec3f& dir);                     // 0x80114F60
    virtual int GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part); // 0x80114FCC
    virtual void* GetBox();                                     // 0x80182CA4
    virtual CollisionVolumeSet* GetVolumes();                       // 0x80182CAC
    virtual ActorInterface* GetIgnoredInterface();                           // 0x80114FD8
    virtual void HandleEvent(int id, void* data, CActor* sender);           // 0x8010D404
    virtual const Vec3f& GetPos();                                          // 0x80182C58
    virtual void* GetShape();                                               // 0x80182C60
    virtual const Vec3f& GetVel();                                          // 0x80182C98

    void ComputeNoCollide() asm("CAvatar__ComputeNoCollide");

    AvatarValueTable& Values() { return (AvatarValueTable&)isOnGround; }
    AvatarMode* CurrentMode() { return modes[mode]; }
    // Stands before SetBounds, otherwise the compiler does not inline it there.
    static void UpdateRadius(ObbShape& b) { b.radius = b.box.hi.Length(); }
    // Makes the box reach from lo to hi, in the space of the avatar.
    void SetBounds(const Vec3f& lo, const Vec3f& hi)
    {
        center = (lo + hi) * 0.5f;
        box.box.hi = (hi - lo) * 0.5f;
        box.box.lo = -box.box.hi;
        UpdateRadius(box);
    }
    // Starts mode i at a place.
    void StartMode(int i, Vec3f* pos, float heading)
    {
        if (i != mode) {
            if (mode <= AVATAR_MODE_ROAM) modes[mode]->End();
            mode = i;
            modes[i]->Place(pos, heading);
            state = modes[mode]->Begin();
        } else {
            modes[i]->Place(pos, heading);
            state = modes[i]->Continue();
        }
    }
};
SIZE_CHECK(CAvatar, 0x6758);
OFFSET_CHECK(CAvatar, footprints, 0x200);

// The pairs of the surface types of the avatar (rows) and of the level (columns), tables\AvaSurf.tbd. Vtable 0x8036A8A8.
class AvatarSurfaceTable : public SurfacePairTable {
public:
    GP(NameTable) rowTypes;             // 0x14
    GP(NameTable) columnTypes;          // 0x18
    S32 rowCount;                       // 0x1C
    S32 columnCount;                    // 0x20

    AvatarSurfaceTable();                                                   // 0x8011D538
    virtual ~AvatarSurfaceTable();                                          // slot 0, 0x8011D570
    virtual void Clear();                                                   // slot 1
    virtual int FindRow(const char* name);                                  // slot 2
    virtual int FindColumn(const char* name);                               // slot 3
    virtual int GetPair(int row, int column);                               // slot 4
    virtual int GetPairNames(int pair, const char** row, const char** column); // slot 5
};
SIZE_CHECK(AvatarSurfaceTable, 0x24);

// The action of the ControllerMap for an input of AvatarInputMap.
struct AvatarButton {
    S32 action;                             // number in ControllerMap
    S32 ignoreShift;                        // it counts with and without ACTION_SHIFT
};

extern "C" {
extern GP(SurfaceTypeTable) gAvatarSurfaceTypes;    // tables\\AvaType.tbl
extern const AvatarButton kAvatarButtons[19];
}

#endif
