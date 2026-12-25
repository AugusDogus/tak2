// CPickup, the things to collect: their setup from the table, bobbing, life and respawn, being taken, thrown and blown up.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/level.h"
#include "game/model.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"
#include "game/inline/helpers.h"

// ts_Actor::scriptFlags of a mover, set and cleared with CMover::onGround.
enum { kScriptOnGround_Pickup = 0x10000000 };

enum {
    kPickupTypes = 54,                  // rows of the table, with "none"
    kPickupKinds = 24,
    kBobSamples = 200                   // of gPickupBobCurve
};

// Events without a name in EventId.
enum {
    kEventPickupTaken = 0xA0006,        // to the holder, also when it goes off
    kEventBlast = EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_TO_AVATARS | EVENT_BLAST,
    kEventPickupTouched = 0x30074,      // data: PickupTouch
    kEventPickupThrown = 0x2003D
};

// A thing that can be unlocked, for the setting pickup_ID_String.
struct UnlockableId {
    GP(const char) name;
    GP(const char) title;
    S32 id;
};

// What SaveRestore saves, followed by the record of CMover.
struct PickupRecord {
    Vec3f home;
    F32 bobTime;                        // 0x0C
    F32 lastSubmersion;                 // 0x10
    S32 id;                             // 0x14
    U8 unk_18;
    char unk_19[7];
    U32 holder;                         // 0x20, its saveKey, 0 for none
    unsigned taken : 1;                 // 0x24
    unsigned landed : 1;
    unsigned breakable : 1;
    unsigned fuseLit : 1;
    F32 fuseTime;                       // 0x28
    F32 takeDelay;                      // 0x2C
    F32 lifeLeft;                       // 0x30
    F32 blinkTime;                      // 0x34
    S32 unk_38;
    F32 respawnLeft;                    // 0x3C
};
SIZE_CHECK(PickupRecord, 0x40);

extern "C" {
extern S32 gRandomSeed;                // random seed
extern S32 gDrawnFrame[];              // number of the frame that is drawn, compare InstanceInfo::drawnFrame
extern Vec3f kZeroVector;              // zero

int FindActorType(const char* name) asm("ActorTypeIdFromName");
U32 CreateEmitter_Pickup(const char* name, const Vec3f* pos, const Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
void SendToHandler(CEventDispatcher* events, int id, void* data, CActor* sender, EventHandler* to) asm("CEventDispatcher__Send");
void SendToActor(CEventDispatcher* events, int id, void* data, CActor* sender, CActor* to) asm("CEventDispatcher__SendTo");
void ShakeCamera(float, float, float, float near, float far, CCameraMgr* camera, Vec3f pos) asm("CCameraMgr__ShakeFrom");
Model** FindModel(LoadContext* files, const char* name, int, int) asm("LoadContext__LoadModel");
CSimple* CreateFromType(const char* type, const char* model, const char* modelPath, const char* script, const Vec3f& pos, float yaw,
                        int visibilitySet) asm("Simple__CreateFromType");
}

GP(const char) gPickupSurfaceNames[2] = { "pickup", "fish" };       // by PickupType::surface

const PickupType kPickupTable[kPickupTypes] = {
    { "feather", PICKUP_FEATHER, kPickupTakenByTouch | kPickupBob | kPickupShadow | kPickup_100000 | kPickupNoSplash | kPickupRespawnOnReset | kPickupRespawnAtHome,
      0, "feather_pickup", "", "g_featherpu2", AVATAR_ITEM_FEATHERS, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 0.7f, { 1.0f, 1.0f, 1.0f }, -1, 60.0f, 0, 0.0f, 1.0f },
    { "tiki", PICKUP_TIKI, kPickupEmitter | kPickupTakenByTouch | kPickupNeedsGround,
      "TikiAttract", "tiki_pickup", "", "g_tiki_pu", AVATAR_ITEM_TIKI, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 3.0f, 3.0f, 3.0f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "spawnfeather", PICKUP_SPAWN_FEATHER, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "g_featherpu2", AVATAR_ITEM_FEATHERS, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 4.0f, 1.55f, 3.33f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "bluefeather", PICKUP_BLUE_FEATHER, kPickupTakenByTouch | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupHiddenAfterRespawn | kPickupThrownAhead,
      0, "feather_pickup", "", "g_featherpu2", AVATAR_ITEM_FEATHERS, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 2.5f, 1.0f, 2.5f }, -1, 0.05f, 10, 0.0f, 1.0f },
    { "purplefeather", PICKUP_PURPLE_FEATHER, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "g_featherpu2", AVATAR_ITEM_FEATHERS, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 3.0f, 1.0f, 3.0f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "yellowfeather", PICKUP_YELLOW_FEATHER, kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupHiddenAfterRespawn | kPickupThrownAhead,
      0, "feather_pickup", "", "g_featherpu2", AVATAR_ITEM_FEATHERS, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 2.5f, 1.0f, 2.5f }, -1, 0.05f, 10, 0.0f, 1.0f },
    { "magicSphere", PICKUP_MAGIC_SPHERE, kPickupEmitter | kPickupHeld | kPickupBob | kPickupShadow,
      "Sphere", "", "", "grab_object", AVATAR_ITEM_MAGIC_SPHERE, 2.0f, kEventPickupTaken, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.5f, 1.5f, 1.5f }, kWeaponMagicSphere, 0.0f, 0, 0.0f, 1.0f },
    { "sunsprite", PICKUP_SUN_SPRITE, kPickupEmitter | kPickupHeld | kPickupGroundOffset,
      "SpriteTrail_Yel", "", "sprite_sparkle", "", AVATAR_ITEM_SUN_SPRITE, 2.0f, kEventPickupTaken, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 3.0f, 1.0f, 3.0f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "ALCMY_Animal", PICKUP_ALCHEMY_ANIMAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral_Purple", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 3.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral_Blue", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 2.5f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral_Green", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral_Yellow", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral_Red", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral_DR_Purple", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.15f, 0.15f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral_DR_Blue", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.15f, 0.15f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral_DR_Green", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.15f, 0.15f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral_DR_Yellow", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.15f, 0.15f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Mineral_DR_Red", PICKUP_ALCHEMY_MINERAL, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_MINERAL, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.15f, 0.15f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Vegetable", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_V_blue_berry", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_V_blue_pinecone", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_V_green_pear", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_V_green_pinecone", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_V_Purple_Berry", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_V_purple_pinecone", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_V_red_melon", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_V_red_pinecone", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_V_yellow_pinecone", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_V_yellow_squash", PICKUP_ALCHEMY_VEGETABLE, kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupThrownAhead,
      0, "feather_pickup", 0, "alchemy_pickup", AVATAR_ITEM_ALCHEMY_VEGETABLE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_Scroll", PICKUP_ALCHEMY_SCROLL, kPickupEmitter | kPickupTakenByTouch | kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      "CardAttract", "CardPickUp", 0, "alchemy_scroll_pickup", AVATAR_ITEM_SCROLLS_A, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 2.0f, 1.0f },
    { "ALCMY_A_purple_grub", PICKUP_ALCHEMY_LIVE_ANIMAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.1f, 0.2f, 0.9f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 1.0f, 1.0f },
    { "ALCMY_A_purple_fly", PICKUP_ALCHEMY_LIVE_ANIMAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.3f, 0.3f, 0.6f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 1.0f, 1.0f },
    { "ALCMY_A_blue_beetle", PICKUP_ALCHEMY_LIVE_ANIMAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.25f, 0.9f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 1.0f, 1.0f },
    { "ALCMY_A_blue_butterfly", PICKUP_ALCHEMY_LIVE_ANIMAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.45f, 0.45f, 0.6f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 1.0f, 1.0f },
    { "ALCMY_A_green_fly", PICKUP_ALCHEMY_LIVE_ANIMAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.3f, 0.3f, 0.6f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 1.0f, 1.0f },
    { "ALCMY_A_yellow_dragonfly", PICKUP_ALCHEMY_LIVE_ANIMAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.25f, 0.35f, 0.6f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 1.0f, 1.0f },
    { "ALCMY_A_red_butterfly", PICKUP_ALCHEMY_LIVE_ANIMAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.45f, 0.45f, 0.6f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 1.0f, 1.0f },
    { "ALCMY_A_dream_slug", PICKUP_ALCHEMY_LIVE_ANIMAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.25f, 0.25f, 0.8f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 1.0f, 1.0f },
    { "ALCMY_A_dream_slugbig", PICKUP_ALCHEMY_LIVE_ANIMAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.25f, 0.25f, 0.8f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 1.0f, 1.0f },
    { "ALCMY_A_dream_fly", PICKUP_ALCHEMY_LIVE_ANIMAL, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "alchemy_pickup", AVATAR_ITEM_ALCHEMY_ANIMAL, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 0.6f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 1.0f, 1.0f },
    { "DreamMana", PICKUP_DREAM_MANA, kPickupEmitter | kPickupTakenByTouch | kPickupRemove | kPickupBob | kPickupShadow | kPickup_100000 | kPickupNoSplash,
      "NMHappyBallTrail", "feather_pickup", 0, "manaball_pickup", AVATAR_ITEM_JUJU, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "MovingDreamMana", PICKUP_DREAM_MANA, kPickupEmitter | kPickupTakenByTouch | kPickupRemove | kPickupShadow | kPickup_100000 | kPickupNoSplash,
      "NMHappyBallTrail", "feather_pickup", 0, "manaball_pickup", AVATAR_ITEM_JUJU, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "bolahead", PICKUP_BOLA_HEAD, kPickupEmitter | kPickupTakenByTouch | kPickupNeedsGround,
      "TikiAttract", "tiki_pickup", "", "g_tiki_pu", AVATAR_ITEM_BOLA_HEAD, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 3.0f, 3.0f, 3.0f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "headshrinker", PICKUP_HEAD_SHRINKER, kPickupMoves | kPickupRemove | kPickupStaysMovable | kPickupGroundOffset | kPickupBob | kPickupShadow | kPickupNoSplash,
      0, "feather_pickup", "", "g_featherpu2", AVATAR_ITEM_NONE, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.5f, 1.5f, 1.5f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "dinkygood", PICKUP_DINKY_GOOD, kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupHiddenAfterRespawn | kPickupThrownAhead,
      "NMHappyBallTrail", "GoodPU_Get", "", "good_pickup", AVATAR_ITEM_FEATHERS, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 2.5f, 1.0f, 2.5f }, -1, 0.05f, 0, 0.0f, 1.0f },
    { "dinkybad", PICKUP_DINKY_BAD, kPickupRemove | kPickupGroundOffset | kPickupShadow | kPickupNoSplash | kPickupHiddenAfterRespawn | kPickupThrownAhead,
      "TikiAttract", "BadPU_Get", "", "bad_pickup", AVATAR_ITEM_FEATHERS, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 2.5f, 1.0f, 2.5f }, -1, 0.05f, 0, 0.0f, 1.0f },
    { "riftPiece", PICKUP_RIFT_PIECE, kPickupEmitter | kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupShadow | kPickupWaitsForGo | kPickupBillboard | kPickupHolographic,
      "RiftPieceAttract", "RiftPieceGot", "", "riftpiece_pickup", AVATAR_ITEM_RIFT_PIECE, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 3.0f, 3.0f, 3.0f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "MiniDreamMana", PICKUP_MINI_DREAM_MANA, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupGroundOffset,
      "NMHappyBallTrail", "feather_pickup", 0, "g_featherpu2", AVATAR_ITEM_JUJU, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "MiniSpawnFeather", PICKUP_MINI_SPAWN_FEATHER, kPickupTakenByTouch | kPickupMoves | kPickupRemove | kPickupGroundOffset,
      "", "feather_pickup", 0, "g_featherpu2", AVATAR_ITEM_FEATHERS, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 0.0f, 1.0f },
    { "ManaMania", PICKUP_MANA_MANIA, kPickupEmitter | kPickupTakenByTouch | kPickupRemove | kPickupBob | kPickupShadow | kPickup_100000 | kPickupNoSplash,
      "NMHappyBallTrail", "feather_pickup", 0, "g_featherpu2", AVATAR_ITEM_MANA_MANIA, 2.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 0.0f, 10.0f },
    { "Dragonfly", PICKUP_DRAGONFLY, kPickupEmitter | kPickupTakenByTouch | kPickupBob | kPickup_100000 | kPickupNoSplash,
      "NMHappyBallTrail", "feather_pickup", 0, "g_featherpu2", AVATAR_ITEM_JUJU, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 3.0f, 0, 0.0f, 50.0f },
    { "none", PICKUP_NONE, 0,
      0, 0, 0, 0, AVATAR_ITEM_NONE, 0.0f, -1, -1,
      kPickupSurface, 0.5f, 0.2f, 0.2f, 1.0f, { 1.0f, 1.0f, 1.0f }, -1, 0.0f, 0, 0.0f, 0.0f }
};

F32 gPickupBobCurve[kBobSamples] = { -1.0f };       // -1: not computed yet

static const UnlockableId kUnlockableIds[] = {
    { "Dinky Flea Flyer 1P", "Flea Flyer - One Player", 0 },
    { "Extras Tak2 Opening Cinematic", "View Tak2 Opening Cinematic", 1 },
    { "Dinky Head Shrink Showdown 1P/2P", "Balloon Head Showdown - One and Two Player", 2 },
    { "Extras Feather Color", "Tak's Feather Color", 3 },
    { "Dinky Vine Climb 2P", "Vine Climb - Two Player", 4 },
    { "Dinky Character Lok", "Lok Character for Dinky Games", 5 },
    { "Extras Increased Manna Magnet", "Increased mana magnet", 6 },
    { "Dinky Arena 1P", "Gloomleaf Arena - One Player", 7 },
    { "Dinky Kayak Krash Kourse 2P", "Krash Kourse - Two Player", 8 },
    { "Extras Commercials", "View Commercials", 9 },
    { "Dinky Catapult Chaos 2P", "Catapult Chaos - Two Player", 10 },
    { "Extras Game Music", "Game music", 11 },
    { "Extras New Particle Effect", "New particle effects", 12 },
    { "Dinky Kayak Kualifier 1P", "Barrel Blitz - One Player", 13 },
    { "Dinky Chicken Skeeball 1P/2P", "Chuckin\222 Chickens - One and Two Player", 14 },
    { "Extras Sound Effects1", "Sound Effects Set 1", 15 },
    { "Dinky Dart Tomb Dodgem 2P", "Dart Tomb Dodgem - Two Player", 16 },
    { "Dinky Character JB", "JB Character for Dinky Games", 17 },
    { "Extras Tak Suit Pictures", "Pictures of the Tak suit", 18 },
    { "Dinky Glide Ride 1P", "Glide Ride - One Player", 19 },
    { "Dinky Character Fauna", "Fauna Character for Dinky Games", 20 },
    { "Dinky Tennis 2P", "Chicken Tennis - Two Player", 21 },
    { "Extras Concept Art", "View Concept Art", 22 },
    { "Dinky Frogger 1P/2P", "Frog Derby - One and Two Player", 23 },
    { "Dinky Character Dead Juju", "Dead Juju Character for Dinky Games", 24 },
    { "Extras Tak1 Game Cinematics", "View Tak1 Game Cinematic", 25 },
    { "Dinky Snowboard Big Air 1P/2P", "Snowboard Air Time - One and Two Player", 26 },
    { "Extras Sound Effects2", "Sound Effects Set 2", 27 },
    { "Extras Tak1 Opening Cinematic", "View Tak1 Opening Cinematic", 28 },
    { "Dinky Character Tlaloc", "Tlaloc Character for Dinky Games", 29 }
};

#define SPAWN_EFFECT(self, name) \
    ParticleEffect__Spawn(name, &(self)->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0)

static inline Flags With(const Flags& f, U32 layer) { Flags r(0); r.v = f.v | layer; return r; }
// About to be deleted, and nothing holds it back.
static inline bool IsDying(const CActor* actor)
{
    bool dying = false;
    if (actor->dying && actor->holdCount <= 0) dying = true;
    return dying;
}
static inline bool IsCarried(const CSimple* actor)
{
    bool carried = true;
    if (!actor->carrier) carried = false;
    return carried;
}
static inline void SetActive(CSimple* self, int active)
{
    if (!self->envActiveLocked) {
        self->envActive = active;
        CSimple__UpdateCollisionMask(self);
    }
}
static inline void StopIgnoring(CPickup* self)
{
    self->ignoreInterface = 0;
    self->ignoreActor = 0;
    self->ignoredActor = 0;
}

CPickup::CPickup() : CMover(*kClass_Pickup)
{
    kind = PICKUP_NONE;
    typeIndex = -1;
    CPickup__InitMembers(this);
}

// A pickup of a kind. A visibility set below 0 is left out.
CPickup::CPickup(int kind, Vec3f position, int visibilitySet) : CMover(*kClass_Pickup)
{
    this->kind = kind;
    CActor::pos = position;
    int row = Pickup__FindTypeByKind(kind);
    typeIndex = row;
    if (row >= 0) CSimple__SetName(this, kPickupTable[row].name);
    if (visibilitySet >= 0) this->visibilitySet = visibilitySet;
    CPickup__InitMembers(this);
}

// A pickup of a type of the table.
CPickup::CPickup(const char* name, Vec3f position) : CMover(*kClass_Pickup)
{
    typeIndex = -1;
    CPickup__SetTypeByName(this, name);
    CActor::pos = position;
    CSimple__SetName(this, name);
    CPickup__InitMembers(this);
}

extern "C" {
// The common part of the constructors. A pickup that already knows its kind is set up at once.
void CPickup__InitMembers(CPickup* self)
{
    self->taken = 0;
    self->info = 0;
    self->emitter = 0;
    if (self->kind) {
        self->Setup();
        self->actorType = FindActorType(self->name);
    }
    self->holder = 0;
    self->thrower = 0;
    self->throwerDistance = 0.65f;
    self->unk_620 = 0;
    self->unk_624.Zero();
    self->unk_63C = 0;
    self->respawnLeft = 0.0f;
    self->takes = 0;
    self->category |= kLayer00000004;
    self->pushHint = kHintImpotent;
    self->excludeMask = self->excludeMask.Plus(kLayer00200000);
}
}

CPickup::~CPickup()
{
    if (emitter) ParticleEmitter__Kill(emitter);
    if (holder) SendToActor(&gEvents, EVENT_ACTOR_REMOVED, this, this, holder);
}

struct ScaleMatrix : Mtx33 {
    ScaleMatrix(const Vec3f& s)
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
};
// Moves the collision box in model units.
static inline void MoveBox(CPickup* self, const Vec3f& offset)
{
    self->obbCenterLocal += offset * ScaleMatrix(self->scale);
    self->obbCenter = self->obbCenterLocal * self->rot + self->CActor::pos;
}
static inline const Vec3f& HalfSize(const CSimple* self) { return self->obbHalfSize; }
static inline float SizeX(const CSimple* self) { return HalfSize(self).x * 2.0f; }
static inline float SizeY(const CSimple* self) { return HalfSize(self).y * 2.0f; }
static inline float SizeZ(const CSimple* self) { return HalfSize(self).z * 2.0f; }
// The vegetables and living animals of the river levels are attracted without a delay.
static inline float MagnetDelay(int kind)
{
    if ((kind == PICKUP_ALCHEMY_LIVE_ANIMAL || kind == PICKUP_ALCHEMY_VEGETABLE) &&
        (Level() == LEVEL_ST1RR1 || Level() == LEVEL_ST1RR2 || Level() == LEVEL_ST2RR3))
        return 0.0f;
    int row = Pickup__FindTypeByKind(kind);
    return kPickupTable[row].magnetDelay;
}

// Setup from the table and, for a pickup of the level, from the settings in pickup_info. The first pickup also computes
// the curve that they bob with: sin(x) + sin(2x), scaled to 1.
int CPickup::Setup()
{
    char* emitterName = 0;
    int stationary = 0;
    if (!CMover::Setup()) return 0;
    chainLayers = kLayer00000020;
    breakable = 0;
    fuseLit = 0;
    fuseTime = 0.0f;
    blinkTime = 0.0f;
    category |= kLayer02000000.Plus(kLayer00000020).Plus(kLayer00000004).Plus(kLayer00000400);
    category &= ~kLayer01000000;
    taken = 0;
    unk_5E4 = 0;
    deathEvents |= EVENT_TO_AVATARS;
    allowDisplace = 0;
    id = -1;
    if (kind == PICKUP_NONE) {
        PropertyStream__OnRead(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "pickup_info");
        char* text = Attr__ReadString(gAttrReader, "pickup_type", "type");
        if (!text) text = name;
        CPickup__SetTypeByName(this, text);
        unsigned bit = Attr__ReadInt(gAttrReader, "pickup_ID", "ID");
        if (bit < 32) id = 1 << bit;
        text = Attr__ReadString(gAttrReader, "pickup_ID_String", "ID_String");
        if (text) id = CPickup__FindUnlockableId(this, text);
        emitterName = Attr__ReadString(gAttrReader, "pickup_emitter", "emitter");
        stationary = Attr__ReadInt(gAttrReader, "pickup_stationary", "") == 1;
    }
    if (typeIndex != -1) {
        info = &kPickupTable[typeIndex];
    } else {
        int i;
        info = 0;
        for (i = 0; !info && kPickupTable[i].kind; i++)
            if (kPickupTable[i].kind == kind) info = &kPickupTable[i];
        if (!info) info = &kPickupTable[i];
    }
    home = Pos();
    oldPos = Pos();
    if (kind == PICKUP_ALCHEMY_ANIMAL) {
        CActor__LoadMotionFrom(this, "environ\\pickups", "ALCMY_Animal.mdb", "ALCMY_Animal.sdb", 0, 0, 0xFFFF);
    } else if (kind == PICKUP_ALCHEMY_LIVE_ANIMAL) {
        char file[50];
        char base[50];
        strcpy(base, modelName);
        sprintf(file, "%s.mdb", base);
        CActor__LoadMotionFrom(this, "environ\\Alchemy", file, "", 0, 0, 0xFFFF);
    }
    emitter = 0;
    if (info->flags & kPickupEmitter) {
        if (emitterName && *emitterName) CPickup__SetEmitter(this, emitterName);
        else CPickup__SetEmitter(this, info->emitter);
    }
    float variation = info->spin * 0.1f;
    float change = RandRange(&gRandomSeed, -variation, variation);
    CSimple__SetRotVelY(this, info->spin + change);
    CSimple__SetSurfaceTypeByName(this, gPickupSurfaceNames[info->surface], 0);
    CPickup__SetStationary(this, (info->flags & (kPickupWaitsForGo | kPickupMoves)) != kPickupMoves || stationary);
    density = info->density;
    bobTime = 0.0f;
    landed = 0;
    takeDelay = 0.5f;
    lifeLeft = 0.0f;
    if (kind == PICKUP_ALCHEMY_MINERAL) {
        if (Level() == LEVEL_ST2RWA || Level() == LEVEL_ST2RWB || Level() == LEVEL_ST2RWC) {
            CSimple__SetBoxSizeX(this, SizeX(this) * 4.0f);
            CSimple__SetBoxSizeY(this, info->scale[1] * SizeY(this));
            CSimple__SetBoxSizeZ(this, SizeZ(this) * 4.0f);
        } else {
            CSimple__SetBoxSizeX(this, info->scale[0] * SizeX(this));
            CSimple__SetBoxSizeY(this, info->scale[1] * SizeY(this));
            CSimple__SetBoxSizeZ(this, info->scale[2] * SizeZ(this));
        }
    } else {
        CSimple__SetBoxSizeX(this, info->scale[0] * SizeX(this));
        CSimple__SetBoxSizeY(this, info->scale[1] * SizeY(this));
        CSimple__SetBoxSizeZ(this, info->scale[2] * SizeZ(this));
    }
    if (kind == PICKUP_ALCHEMY_MINERAL) CMover__SetStepUpHeight(this, 0.1f);
    if (info->flags & kPickupGroundOffset) {
        Model* model = Instance__GetModelAtLevel(ts, 0);
        Vec3f offset(0.0f, -model->box.lo.y, 0.0f);
        CSimple__SetModelOffset(this, &offset, 0);
        MoveBox(this, offset);
    }
    if (info->flags & kPickupShadow) {
        CSimple__AddShadow(this, info->shadowWidth, info->shadowLength);
        CSimple__SetShadowAlpha(this, info->shadowAlpha);
    }
    if (info->flags & kPickupBillboard) ts->flags |= kInstanceBillboard;
    if (info->flags & kPickupHolographic) Instance__SetHolographic(ts, 1);
    lastSubmersion = 0.0f;
    if (gPickupBobCurve[0] == -1.0f) {
        float start = -kPI;
        float top = 0.0f;
        int i;
        for (i = 0; i < kBobSamples; i++) {
            float x = (float)i;
            float step = kTwoPI * 0.005f;
            x = x * step + start;
            float height = sinf(x);
            height += sinf(x * 2.0f);
            gPickupBobCurve[i] = height;
            float size = Abs(height);
            if (size > top) top = size;
        }
        for (i = 0; i < kBobSamples; i++) gPickupBobCurve[i] /= top;
    }
    if (info->flags & (kPickupMoves | kPickupHeld)) SceneMgr__ReattachInstance(ts, 0);
    breakable = (info->flags >> 16) & 1;    // kPickupBreakable
    if (breakable) CEventDispatcher__Register(&gEvents, this, EVENT_TO_ACTORS);
    if (info && info->loopSound && *info->loopSound) sounds->PlaySoundNoOffset(info->loopSound);
    magnetDelay = MagnetDelay(kind);
    return 1;
}

extern "C" {
// First row of the table for a kind, -1 if there is none.
int Pickup__FindTypeByKind(int kind)
{
    for (int i = 0; i < kPickupTypes; i++)
        if (kPickupTable[i].kind == kind) return i;
    return -1;
}

// Row of the table by name, -1 if there is none.
int Pickup__FindTypeByName(const char* name)
{
    if (name && *name) {
        int count = kPickupTypes;
        for (int i = 0; i < count; i++)
            if (!strcasecmp(kPickupTable[i].name, name)) return i;
    }
    return -1;
}

// Sets the type by name if it is not known yet, and the kind.
void CPickup__SetTypeByName(CPickup* self, const char* name)
{
    if (self->typeIndex == -1) self->typeIndex = Pickup__FindTypeByName(name);
    int row = self->typeIndex;
    if (row >= 0) self->kind = kPickupTable[row].kind;
}

// A pickup that is not stationary falls until it lands.
void CPickup__SetStationary(CPickup* self, int stationary)
{
    CFloater__SetStationary(self, stationary);
    if (stationary) self->gravity = 0.0f;
    else {
        float gravity = self->defaultGravity;
        self->onGround = stationary;
        self->gravity = gravity;
        self->ts->scriptFlags &= ~kScriptOnGround_Pickup;
    }
}
}

// Timers of one frame: life, respawn, fuse, blinking before the end. Also bobbing, landing and the splash in water.
void CPickup::PreUpdate()
{
    CMover::PreUpdate();
    if (lifeLeft > 0.0f) {
        lifeLeft -= gTime.dt;
        if (lifeLeft <= 0.0f) {
            if (info && info->takenEffect && *info->takenEffect) SPAWN_EFFECT(this, info->takenEffect);
            if (unk_63C) CPickup__OnLifeEnd(this);
            CActor__MarkForDeath(this, 0.0f);
        }
    }
    if (respawnLeft != 0.0f) {
        respawnLeft -= gTime.dt;
        if (respawnLeft > 0.0f) {
            SetActive(this, 0);
        } else {
            respawnLeft = 0.0f;
            Hide(0);
            CSimple__HideShadow(this, 0);
            CProtagonist__EnableCollision(this);
            CFloater__SetMovingToPos(this, 0);
            if (info->flags & kPickupBob) CPickup__UpdateBob(this);
            if (info->flags & kPickupHiddenAfterRespawn) {
                CSimple__SetAlpha(this, 0.0f);
                CSimple__HideShadow(this, 1);
            }
            if (info->takenEffect && *info->takenEffect) SPAWN_EFFECT(this, info->takenEffect);
            if (info->kind == PICKUP_FEATHER && !(gLevels[Level()].flags & LEVEL_DINKY_GAME)) CPickup__UsePurpleFeatherModel(this);
        }
    }
    if (!envActive) return;
    if (fuseLit) {
        if (fuseTime <= 0.0f) CPickup__BlowUp(this, 0);
        else fuseTime -= gTime.dt;
    }
    if (takeDelay > 0.0f) takeDelay -= gTime.dt;
    if (blinkTime > 0.0f) {
        blinkTime -= gTime.dt;
        if (blinkTime <= 0.0f) {
            if (ts->flags & kInstanceHidden) {
                blinkTime = lifeLeft * 0.25f;
                Hide(0);
            } else {
                blinkTime = RandRange(&gRandomSeed, 0.1f, 0.25f);
                Hide(1);
            }
        }
    }
    if (thrower) {
        if ((CActor::pos - thrower->pos).Length() > throwerDistance) {
            StopIgnoring(this);
            thrower = 0;
        }
    }
    if (landed || (onGround && LenSq(vel) == 0.0f)) {
        vel = kZeroVector;
        if (!(info->flags & kPickupStaysMovable)) CFloater__SetStationary(this, 1);
        if (!thrower) StopIgnoring(this);
    }
    if ((info->flags & kPickupBob) && !fuseLit) {
        if (forceFirstFrame) {
            bobTime += RandRange(&gRandomSeed, 0.0f, 1.0f);
            CPickup__UpdateBob(this);
        }
        if (ts->info->drawnFrame == gDrawnFrame[0]) {
            bobTime += gTime.dt;
            CPickup__UpdateBob(this);
        }
    }
    if (IsStationary()) return;
    if (info->flags & kPickupNoSplash) return;
    if (percentSubmerged > 0.0f && lastSubmersion == 0.0f) {
        SPAWN_EFFECT(this, "OneHand_Object_splash");
        Sfx__Play3DAtPos("water_splash", &this->CActor::pos, 0);
    }
    lastSubmersion = percentSubmerged;
}

void CPickup::UpdateModel() { CMover::UpdateModel(); }

// Stays awake while its fuse burns or somebody has just thrown it.
void CPickup::UpdateEnvActive()
{
    if (fuseLit || thrower) {
        SetActive(this, 1);
    } else
        CMover::UpdateEnvActive();
}

extern "C" {
// It was taken: sends the event of the table, plays the effects, and removes it or hides it until it comes back.
void CPickup__OnTaken(CPickup* self, CActor* taker)
{
    if (self->info->flags & (kPickupSendEvent | kPickupSendEventToTaker)) {
        if (self->info->flags & kPickupSendEvent)
            SendToHandler(&gEvents, self->info->event, (void*)self->info->eventData, self, 0);
        if (self->info->flags & kPickupSendEventToTaker)
            self->CSimple::HandleEvent(self->info->event, (void*)self->info->eventData, taker);
    }
    if (self->info->flags & kPickupRemove) CActor__MarkForDeath(self, 0.0f);
    if (self->emitter) {
        ParticleEmitter__Kill(self->emitter);
        self->emitter = 0;
    }
    if (self->info && self->info->loopSound && *self->info->loopSound) self->sounds->Stop(self->info->loopSound);
    if (self->info && self->info->takenEffect && *self->info->takenEffect)
        SPAWN_EFFECT(self, self->info->takenEffect);
    if (self->info && self->info->takenSound && *self->info->takenSound)
        Sfx__Play3DAtPos(self->info->takenSound, &self->CActor::pos, 0);
    if (self->info && self->info->respawnTime != 0.0f) {
        self->respawnLeft = self->info->respawnTime;
        self->takes++;
        if (self->info->flags & kPickupRespawnAtHome) self->CActor::pos = self->home;
        if (self->info->maxTakes && self->takes > self->info->maxTakes) CActor__MarkForDeath(self, 0.0f);
        self->Hide(1);
        CSimple__HideShadow(self, 1);
        CProtagonist__DisableCollision(self);
        if (self->info->flags & kPickupThrownAhead) self->CActor::pos += taker->vel * self->respawnLeft;
    }
}
}

// Touched: whoever answers kEventPickupTouched takes it. On a teeter a pickup that stays in place goes off.
void CPickup::OnTouched(CActor* other, Contact* contact)
{
    if (takeDelay > 0.0f) return;
    if (!IsType(other, kClass_Protagonist)) return;
    if (IsDying(this)) return;
    if (ts->flags & kInstanceHidden) return;
    if (taken) return;
    if (!(info->flags & kPickupMoves) && other && IsType(other, kClass_Simple) && ((CSimple*)other)->actorType == ACTOR_TEETER) {
        CPickup__BlowUp(this, 1);
        return;
    }
    if (thrower && other == thrower) return;
    Vec3f up(0.0f, 1.0f, 0.0f);
    if (CPickup__OfferTo(this, other, CActor::pos, up) == 1) {
        CMover::OnTouched(other, contact);
        CPickup__OnTaken(this, other);
    }
}

extern "C" {
// Offers the pickup to an actor, or to the rider if that is a mount or a catapult. Not zero if it was taken.
int CPickup__OfferTo(CPickup* self, CActor* other, const Vec3f& pos, const Vec3f& up)
{
    PickupTouch touch;
    PickupTouch* data = &touch;
    touch.pickup = self;
    touch.pos = pos;
    touch.up = up;
    touch.taken = 0;
    SendToActor(&gEvents, kEventPickupTouched, data, self, other);
    if (!touch.taken) {
        if (IsType(other, kClass_Mover)) {
            if (((CMover*)other)->rider) SendToActor(&gEvents, kEventPickupTouched, data, self, ((CMover*)other)->rider);
        } else if (IsType(other, kClass_Catapult)) {
            if (((CCatapult*)other)->rider) SendToActor(&gEvents, kEventPickupTouched, data, self, ((CCatapult*)other)->rider);
        }
    }
    return touch.taken;
}

// The parts of the event data. The receiver stores its answer through *taken.
void Pickup__GetHitResponseData(PickupTouch* touch, CPickup** pickup, Vec3f* pos, Vec3f* up, S32** taken)
{
    *pickup = touch->pickup;
    *pos = touch->pos;
    *up = touch->up;
    *taken = &touch->taken;
}

// Height above home, 0.25 to 0.75, from the bob curve with a period of 4 seconds. Not while it moves to a point.
void CPickup__UpdateBob(CPickup* self)
{
    if (self->movingToPos) return;
    int i = (int)floorf(fmodf(self->bobTime * 0.25f, 1.0f) * 200.0f);
    CFloater__SetHeight(self, self->home.y + (gPickupBobCurve[i] * 0.25f + 0.5f));
}
}

// No collision while it is hidden, taken or carried.
int CPickup::GetCollisionUse()
{
    int bits = collisionParticipating;
    if (bits != -1) return bits;
    if (!envActive) return 0;
    if (ts->flags & kInstanceHidden) return 0;
    if (taken) return 0;
    if (info && !(info->flags & kPickupMoves)) return 5;
    if (ballistic.active) return 2;
    if (IsCarried(this)) return 0;
    if (IsStationary()) return 5;
    return 7;
}

extern "C" {
// It is taken or destroyed: it does not move any more, and the holder is told.
void CPickup__NotifyTaken(CPickup* self)
{
    CActor* holder = self->holder;
    self->landed = 1;
    if (holder) SendToActor(&gEvents, kEventPickupTaken, self, self, holder);
}

// Without effect, for Pickup__SpawnedByJar.
void CPickup__SpawnedByJar(CPickup* self) {}

// Lets go of a pickup that was taken. It does not collide with the thrower until it is throwerDistance away.
void CPickup__Release(CPickup* self, CActor* thrower)
{
    if (self->taken) {
        self->unk_5E4 = 0;
        self->taken = 0;
        self->landed = 0;
        self->Hide(0);
        CPickup__SetStationary(self, 0);
        EventHandler& handler = *self;
        SendToHandler(&gEvents, kEventPickupThrown, self, self, &handler);
    }
    self->thrower = thrower;
    ActorInterface* collision = thrower->collision;
    self->ignoreInterface = collision;
    if (collision) {
        self->ignoreActor = collision->GetActor();
        CActor* ignored = self->ignoreInterface->GetActor();
        U32 groups = gIgnoredActorEvents;
        self->ignoredActor = ignored;
        if (groups) ignored->deathEvents |= groups;
    } else {
        self->ignoreActor = (CActor*)collision;
        self->ignoredActor = (CActor*)collision;
    }
}

// Kind of the pickup that gives an inventory item, PICKUP_NONE if there is none. Only looks at the first 24 rows.
int Pickup__KindFromInventoryId(int inventoryId)
{
    for (int i = 0; i < kPickupKinds; i++)
        if (inventoryId == kPickupTable[i].inventoryId) return kPickupTable[i].kind;
    return PICKUP_NONE;
}
}

static inline bool IsLevel(const GameSetup* setup, int level) { return setup->level == level; }

// A blast lights the fuse of a breakable pickup, 0.2 seconds for each unit of distance. Two events reset the pickups:
// in the river levels and three mini games they return home. EVENT_GO starts a pickup on its path.
void CPickup::HandleEvent(int id, void* data, CActor* sender)
{
    CMover::HandleEvent(id, data, sender);
    if (id == kEventBlast && breakable && !IsDying(this) && (ts->flags & kInstanceHidden) == 0) {
        BlastEvent* blast = (BlastEvent*)data;
        float distSq = LenSq(CActor::pos - blast->pos);
        if (distSq < blast->innerRadius * blast->innerRadius) {
            float delay = sqrtf(distSq) * 0.2f;
            if (fuseLit) {
                if (delay < fuseTime) fuseTime = delay;
            } else {
                fuseLit = 1;
                fuseTime = delay;
            }
        }
    }
    if (id == 0xC0039 || id == 0xA014E) {
        GameSetup* setup = gWorld->setup;
        if (IsLevel(setup, LEVEL_ST1RR1) || IsLevel(setup, LEVEL_ST1RR2) || IsLevel(setup, LEVEL_ST2RR3) ||
            IsLevel(setup, LEVEL_D_KUALIFIER) || IsLevel(setup, LEVEL_D_KRASHKOURSE) || IsLevel(setup, LEVEL_D_GLIDE))
            CActor::pos = home;
        if (info && (info->flags & kPickupRespawnOnReset) && respawnLeft != 0.0f) respawnLeft = 0.001f;
    }
    if (id == (EVENT_TO_ACTORS | EVENT_GO) && (info->flags & kPickupWaitsForGo) && path) {
        followingPath = 1;
        CPickup__SetStationary(this, 0);
    }
}

extern "C" {
// Goes off. With a projectile weapon in its table row it sends the blast of that weapon; quiet leaves out the blast and
// the shaking of the camera. It is removed after 2 seconds.
void CPickup__BlowUp(CPickup* self, int quiet)
{
    if (self->info && self->info->weaponType != -1) {
        WeaponDef* weapon = (WeaponDef*)WeaponRegistry__Find(&gWorld->weapons, self->info->weaponType);
        if (weapon && weapon->GetKind() == kWeaponProjectile) {
            MissileDef* def = &((ProjectileWeaponDef*)weapon)->missile;
            if (!quiet) ShakeCamera(0.5f, 0.4f, 20.0f, 5.0f, 15.0f, gCameraMgr, self->CActor::pos);
            Sfx__Play3DAtPos(def->hitSound, &self->CActor::pos, 0);
            SPAWN_EFFECT(self, def->hitEffect);
            SPAWN_EFFECT(self, "napefire");
            SPAWN_EFFECT(self, "napejar_explode");
            BlastEvent blast;
            blast.kind = 5;
            blast.owner = self->kind;
            blast.pos = self->CActor::pos;
            blast.innerRadius = def->force * 0.5f;
            blast.radius = def->force;
            blast.power = def->damage;
            blast.knockUp = 1;
            if (!quiet) {
                CEventDispatcher__SendToAll(&gEvents, kEventBlast, &blast, self);
                ShakeCamera(0.5f, 0.25f, 20.0f, 5.0f, 15.0f, gCameraMgr, self->CActor::pos);
            }
        }
    }
    self->fuseLit = 0;
    self->fuseTime = 0.0f;
    SendToHandler(&gEvents, EVENT_TO_AVATARS | EVENT_ACTOR_REMOVED, 0, self, 0);
    if (self->holder) SendToActor(&gEvents, kEventPickupTaken, self, self, self->holder);
    self->Hide(1);
    CActor__MarkForDeath(self, 2.0f);
}

// Replaces the emitter, which follows the pickup.
void CPickup__SetEmitter(CPickup* self, const char* name)
{
    if (self->emitter) {
        ParticleEmitter__Kill(self->emitter);
        self->emitter = 0;
    }
    self->emitter = CreateEmitter_Pickup(name, &self->CActor::pos, &self->vel, 0, 0, 0, 0, 0, -1);
}

// Takes the pickup out of play. It is still drawn with this alpha, or hidden if that is 0.
void CPickup__Disable(CPickup* self, float alpha)
{
    if (self->emitter) Emitter__Deactivate(self->emitter);
    CProtagonist__DisableCollision(self);
    Instance__SetHolographic(self->ts, 1);
    if (alpha == 0.0f) {
        self->Hide(1);
        CSimple__HideShadow(self, 1);
    } else
        self->ts->alpha = alpha;
}

// Brings back a pickup after CPickup__Disable.
void CPickup__Enable(CPickup* self)
{
    if (self->emitter) Emitter__Activate(self->emitter);
    CProtagonist__EnableCollision(self);
    Instance__SetHolographic(self->ts, 0);
    self->Hide(0);
    CSimple__HideShadow(self, 0);
    self->ts->alpha = 1.0f;
}

// Launches a feather: 0 yellow, 1 purple, 2 blue, 3 plain. With -1 it is purple, or yellow by a chance that grows as the
// health of the first player goes down. It disappears after `life` seconds.
void Pickup__SpawnFeather(const Vec3f& pos, const Vec3f& vel, int visibilitySet, int feather, float life)
{
    CAvatar* player = gWorld->GetPlayer(0);
    if (feather == -1) {
        float chance;
        if (player->health < 0.25f) chance = 0.2f;
        else if (player->health < 0.5f) chance = 0.15f;
        else if (player->health < 0.74f) chance = 0.1f;
        else chance = 0.0f;
        float random = RandRange(&gRandomSeed, 0.0f, 1.0f);
        feather = 1;
        if (random < chance) feather = chance == 0.0f;
    }
    int kind;
    switch (feather) {
    case 0: kind = PICKUP_YELLOW_FEATHER; break;
    case 1: kind = PICKUP_PURPLE_FEATHER; break;
    case 2: kind = PICKUP_BLUE_FEATHER; break;
    case 3: kind = PICKUP_FEATHER; break;
    default: return;
    }
    CPickup* pickup = Pickup__CreateByKind(kind, pos, visibilitySet);
    if (pickup) {
        pickup->vel = vel;
        CPickup__SetDeathTimer(pickup, life);
        CPickup__SetStationary(pickup, 0);
        CActor__ClearSaveState(pickup);
        CMover__SetStepUpHeight(pickup, 0.1f);
    }
}

// Called at the end of the life when unk_63C is set, does nothing.
void CPickup__OnLifeEnd(CPickup* self) {}

// Limits the life to so many seconds; a shorter limit stays. It blinks in the last fifth or so.
void CPickup__SetDeathTimer(CPickup* self, float seconds)
{
    float left = self->lifeLeft;
    if (left != 0.0f && seconds > left) return;
    self->lifeLeft = seconds;
    float part = RandRange(&gRandomSeed, 0.75f, 0.85f);
    self->blinkTime = self->lifeLeft * part;
}

// Number of an unlockable by name, -1 if there is none.
int CPickup__FindUnlockableId(CPickup* self, const char* name)
{
    const UnlockableId* entry = kUnlockableIds;
    const UnlockableId* last = &kUnlockableIds[29];
    do {
        if (strcmp(entry->name, name) == 0) goto found;
        entry++;
    } while (entry <= last);
    return -1;
found:
    return entry->id;
}
}

const char* CPickup::GetTypeName() { return "Pickup"; }

extern "C" {
// How often it was taken, from a saved game. A feather that was taken before looks like a purple one.
void CPickup__SetTakes(CPickup* self, int takes)
{
    const PickupType* info = self->info;
    self->takes = takes;
    if (!info && self->typeIndex != -1) self->info = &kPickupTable[self->typeIndex];
    if (self->info->kind == PICKUP_FEATHER && self->takes > 0) CPickup__UsePurpleFeatherModel(self);
}

// Gives it the model of the purple feather, if that is loaded.
void CPickup__UsePurpleFeatherModel(CPickup* self)
{
    Model** model = FindModel(&gDataPath, "replace\\purplefeather", 0, 0);
    if (model) self->ts->model = *model;
}

// Creates a pickup of a kind at a place, 0 if that fails. It does not collide with missiles and other pickups.
CPickup* Pickup__CreateByKind(int kind, const Vec3f& pos, int visibilitySet)
{
    static S32 ready = 0;                           // names is filled
    static GP(const char) names[kPickupKinds];      // type name of each kind, 0 for none
    if (!ready) {
        for (int i = 0; i < kPickupKinds; i++) {
            int row = Pickup__FindTypeByKind(i);
            if (row != -1) names[i] = kPickupTable[row].name;
            else names[i] = 0;
        }
        ready = 1;
    }
    if (kind < kPickupKinds) {
        if (!names[kind]) return 0;
        CPickup* pickup = (CPickup*)CreateFromType(names[kind], names[kind], "", "", pos, 0.0f, visibilitySet);
        pickup->excludeMask = With(With(pickup->excludeMask, kLayer00000001.v), kLayer00000020.v);
        return pickup;
    }
    return 0;
}

int CPickup__GetRecordSize(CPickup* self) { return sizeof(PickupRecord); }
}

int CPickup::GetSaveSize() { return CPickup__GetRecordSize(this) + CMover::GetSaveSize(); }

int CPickup::SaveRestore(void* data, int save)
{
    PickupRecord* record = (PickupRecord*)data;
    if (save) {
        record->home = home;
        record->bobTime = bobTime;
        record->lastSubmersion = lastSubmersion;
        record->id = id;
        record->unk_18 = unk_5E8;
        record->taken = taken;
        record->landed = landed;
        record->holder = 0;
        record->breakable = breakable;
        record->fuseLit = fuseLit;
        record->fuseTime = fuseTime;
        record->takeDelay = takeDelay;
        record->lifeLeft = lifeLeft;
        record->blinkTime = blinkTime;
        record->unk_38 = unk_63C;
        record->respawnLeft = respawnLeft;
        if (holder) record->holder = holder->saveKey;
    } else {
        home = record->home;
        bobTime = record->bobTime;
        lastSubmersion = record->lastSubmersion;
        id = record->id;
        unk_5E8 = record->unk_18;
        taken = record->taken;
        landed = record->landed;
        holder = 0;
        breakable = record->breakable;
        fuseLit = record->fuseLit;
        fuseTime = record->fuseTime;
        takeDelay = record->takeDelay;
        lifeLeft = record->lifeLeft;
        blinkTime = record->blinkTime;
        unk_63C = record->unk_38;
        respawnLeft = record->respawnLeft;
        if (record->holder) holder = (CActor*)CActorMgr__FindBySaveKey(record->holder);
    }
    CMover::SaveRestore((char*)record + CPickup__GetRecordSize(this), save);
    return CPickup::GetSaveSize();
}
