#ifndef GAME_PICKUPS_H
#define GAME_PICKUPS_H
// Things to collect.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/floater.h"
#include "game/rigid_body.h"

class CAvatar;
class CPickup;
class CShatterPieces;
struct Emitter;
struct Instance;
struct ModelRef;

// PickupType::kind and CPickup::kind, named after the rows of the pickup table.
enum PickupKind {
    PICKUP_NONE = 0,
    PICKUP_FEATHER = 1,
    PICKUP_TIKI = 2,
    PICKUP_YELLOW_FEATHER = 3,
    PICKUP_PURPLE_FEATHER = 4,
    PICKUP_BLUE_FEATHER = 5,
    PICKUP_SPAWN_FEATHER = 6,
    PICKUP_SUN_SPRITE = 7,
    PICKUP_MAGIC_SPHERE = 8,
    PICKUP_ALCHEMY_ANIMAL = 9,
    PICKUP_ALCHEMY_MINERAL = 10,
    PICKUP_ALCHEMY_VEGETABLE = 11,
    PICKUP_ALCHEMY_SCROLL = 12,
    PICKUP_DREAM_MANA = 13,
    PICKUP_BOLA_HEAD = 14,
    PICKUP_HEAD_SHRINKER = 15,
    PICKUP_RIFT_PIECE = 16,
    PICKUP_DINKY_GOOD = 17,
    PICKUP_DINKY_BAD = 18,
    PICKUP_MINI_DREAM_MANA = 19,
    PICKUP_MINI_SPAWN_FEATHER = 20,
    PICKUP_MANA_MANIA = 21,
    PICKUP_ALCHEMY_LIVE_ANIMAL = 22,
    PICKUP_DRAGONFLY = 23
};

// PickupType::flags, the ones whose effect is known.
enum PickupFlags {
    kPickupTakenByButton = 0x1,         // a swimmer takes it with the button
    kPickupEmitter = 0x2,               // runs its emitter
    kPickupTakenByTouch = 0x4,
    kPickupHeld = 0x8,                  // the avatar takes it into the hand
    kPickupSendEvent = 0x10,            // the event goes to every receiver of its group
    kPickupSendEventToScript = 0x20,     // the event goes to the script of the pickup, with the taker as its sender
    kPickupMoves = 0x40,                // not stationary, and collides like any mover
    kPickupRemove = 0x100,              // removed when taken
    kPickupStaysMovable = 0x200,        // not made stationary when it lands
    kPickupNotUnderWater = 0x800,       // not taken while it is in the water
    kPickupGroundOffset = 0x1000,       // model and box are moved so that the bottom of the model is at its position
    kPickupBob = 0x2000,                // moves up and down with gPickupBobCurve
    kPickupShadow = 0x4000,
    kPickupNeedsGround = 0x8000,        // taken only by an avatar on the ground
    kPickupBreakable = 0x10000,         // goes off when a blast reaches it
    kPickupWheelB = 0x20000,            // an item for row B or A of the item wheel; no pickup has them
    kPickupWheelA = 0x40000,
    kPickup_100000 = 0x100000,
    kPickupNoSplash = 0x200000,
    kPickupRespawnOnReset = 0x400000,   // comes back at once when everything is reset
    kPickupRespawnAtHome = 0x800000,
    kPickupHiddenAfterRespawn = 0x1000000,  // comes back with alpha 0 and without a shadow
    kPickupThrownAhead = 0x2000000,     // comes back in front of the actor that took it
    kPickupWaitsForGo = 0x4000000,      // stationary until EVENT_GO sends it along its path
    kPickupBillboard = 0x10000000,
    kPickupHolographic = 0x20000000
};

// PickupType::surface, the surface that a pickup has for others.
enum PickupSurface {
    kPickupSurface = 0,             // "pickup"
    kPickupSurfaceFish = 1          // "fish", no row has it
};

// Row of the pickup table.
struct PickupType {
    GP(char) name;
    S32 kind;                       // 0x04, PickupKind
    U32 flags;                      // 0x08, PickupFlags
    GP(char) emitter;               // 0x0C
    GP(char) takenEffect;           // 0x10
    GP(char) loopSound;             // 0x14, plays until the pickup is taken
    GP(char) takenSound;            // 0x18
    S32 inventoryId;                // 0x1C
    F32 spin;                       // 0x20, turning speed, varied by 10 percent
    S32 event;                      // 0x24
    S32 eventData;                  // 0x28
    S32 surface;                    // 0x2C, PickupSurface
    F32 density;                    // 0x30
    F32 shadowWidth;                // 0x34
    F32 shadowLength;               // 0x38
    F32 shadowAlpha;                // 0x3C
    F32 scale[3];                   // 0x40, of the collision box
    S32 weaponType;                 // 0x4C, weapon definition used when it goes off
    F32 respawnTime;                // 0x50, 0: stays away
    S32 maxTakes;                   // 0x54, removed when it is taken once more than that, 0: no limit
    F32 magnetDelay;                // 0x58
    F32 amount;                     // 0x5C
};
SIZE_CHECK(PickupType, 0x60);
OFFSET_CHECK(PickupType, inventoryId, 0x1C);
OFFSET_CHECK(PickupType, scale, 0x40);
OFFSET_CHECK(PickupType, amount, 0x5C);

// A thing to collect. Name from the debug print of the class sizes.
class CPickup : public CMover {
public:
    GP(CActor) holder;              // 0x5CC, told when the pickup goes off or lands
    F32 magnetDelay;                // 0x5D0, seconds in reach until it is drawn to the avatar
    S32 kind;                       // 0x5D4, PickupKind
    S32 typeIndex;                  // 0x5D8, row of the table, -1: look it up by kind
    GP(const PickupType) info;      // 0x5DC
    S32 taken;                      // 0x5E0
    S32 unk_5E4;                    // set to 0, never read
    U8 unk_5E8;                     // only saved
    char unk_5E9[3];
    U32 emitter;                    // 0x5EC, id of an Emitter
    Vec3f home;                     // 0x5F0
    S32 landed;                     // 0x5FC
    S32 id;                         // 0x600, a bit from the setting pickup_ID or the value of pickup_ID_String
    S32 breakable;                  // 0x604
    S32 fuseLit;                    // 0x608, goes off when fuseTime runs out
    F32 fuseTime;                   // 0x60C
    F32 bobTime;                    // 0x610
    F32 lastSubmersion;             // 0x614
    GP(CActor) thrower;             // 0x618, cannot take it until it is throwerDistance away
    F32 throwerDistance;            // 0x61C
    S32 unk_620;                    // set to 0, never read, as the next one
    Vec3f unk_624;
    F32 takeDelay;                  // 0x630
    F32 lifeLeft;                   // 0x634, 0: no limit
    F32 blinkTime;                  // 0x638, until it is shown or hidden before its life ends
    S32 exclusive;                  // 0x63C, once an avatar takes it the others with it disappear within 5 seconds
    F32 respawnLeft;                // 0x640
    S32 takes;                      // 0x644

    CPickup();                                                          // 0x80099A54
    CPickup(int kind, Vec3f position, int visibilitySet);                      // 0x80099AD4
    CPickup(const char* name, Vec3f position);                          // 0x80099BA8
    virtual const char* GetTypeName();                                  // slot 4, 0x8009C194
    virtual ~CPickup();                                                 // slot 6, 0x80099D30
    virtual void Hide(int hide);                                   // slot 11, 0x80182694
    virtual void UpdateModel();                                           // slot 12, 0x8009AEE0
    virtual void PreUpdate();                                           // slot 14, 0x8009A8D8
    virtual int GetSaveSize();                                            // slot 22, 0x8009C380
    virtual int SaveRestore(void* record, int save);                      // slot 23, 0x8009C3BC
    virtual void OnTouched(CActor* other, Contact* contact);      // slot 33, 0x8009B22C
    virtual int Setup();                                           // slot 45, 0x80099DCC
    virtual void UpdateEnvActive();                                          // slot 50, 0x8009AF00
    virtual int GetCollisionUse();                                           // slot 55, 0x8009B5AC
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x8009B810
};
SIZE_CHECK(CPickup, 0x648);
OFFSET_CHECK(CPickup, info, 0x5DC);
OFFSET_CHECK(CPickup, emitter, 0x5EC);
OFFSET_CHECK(CPickup, id, 0x600);
OFFSET_CHECK(CPickup, thrower, 0x618);
OFFSET_CHECK(CPickup, lifeLeft, 0x634);
#ifdef UNIT_COPIES       // see game/unit.h
inline void CPickup::Hide(int hide)
{
    CActor__Hide(this, hide);
    CSimple__UpdateCollisionMask(this);
}
#endif

extern "C" {
extern const PickupType kPickupTable[];     // the pickup table, 54 rows, the last is "none"
extern F32 gPickupBobCurve[200];               // height of a bobbing pickup over one period, -1 to 1
}

#endif
