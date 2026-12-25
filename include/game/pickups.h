#ifndef GAME_PICKUPS_H
#define GAME_PICKUPS_H
// Things to collect and things that break: pickups, breakable objects and the pieces they leave.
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
    kPickupTakenByButton = 0x1,         // under water: taken with the button
    kPickupEmitter = 0x2,               // runs its emitter
    kPickupTakenByTouch = 0x4,
    kPickupHeld = 0x8,                  // the avatar takes it into the hand
    kPickupSendEvent = 0x10,            // the event goes to every receiver of its group
    kPickupSendEventToTaker = 0x20,     // the event goes to the handler of the actor that takes it
    kPickupMoves = 0x40,                // not stationary, and collides like any mover
    kPickupRemove = 0x100,              // removed when taken
    kPickupStaysMovable = 0x200,        // not made stationary when it lands
    kPickupNotUnderWater = 0x800,       // not taken while it is in the water
    kPickupGroundOffset = 0x1000,       // the box is lowered by the height of the model
    kPickupBob = 0x2000,                // moves up and down with gPickupBobCurve
    kPickupShadow = 0x4000,
    kPickupNeedsGround = 0x8000,        // taken only by an avatar on the ground
    kPickupBreakable = 0x10000,         // goes off when a blast reaches it
    kPickupWheelA = 0x20000,            // an item for one of the rows of the item wheel
    kPickupWheelB = 0x40000,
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
    S32 maxTakes;                   // 0x54, removed after so many, 0: no limit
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
    S32 unk_5E4;
    U8 unk_5E8;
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
    S32 unk_620;
    Vec3f unk_624;
    F32 takeDelay;                  // 0x630
    F32 lifeLeft;                   // 0x634, 0: no limit
    F32 blinkTime;                  // 0x638, until it is shown or hidden before its life ends
    S32 unk_63C;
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

// A piece that a breakable object turns into.
struct BreakPiece {
    GP(Instance) model;             // hidden, stands where the piece starts
    GP(CShatterPieces) debris;      // 0x04, 0 until the object breaks
    Vec3f offset;                   // 0x08
    GP(BreakPiece) next;            // 0x14
};
SIZE_CHECK(BreakPiece, 0x18);

// CExploder::subType, from the setting sub_type.
enum ExploderSubType {
    EXPLODER_LOG_JAM_A = 1,         // "RR1 - Log Jam A"
    EXPLODER_LOG_JAM_B = 2,
    EXPLODER_RR2_BREAKABLE_A = 3,
    EXPLODER_RR2_BREAKABLE_B = 4,
    EXPLODER_RR3_BREAKABLE_A = 5,
    EXPLODER_RR3_BREAKABLE_B = 6,
    EXPLODER_NATURAL_BRIDGE = 7,    // "AnmlTmpl - Natural Bridge"
    EXPLODER_RIFT_KILL = 8          // "RiftKill - Breakable"
};

// A breakable object. Name from the debug print of the class sizes; members named after the settings of exploder_info.
class CExploder : public CMover {
public:
    char basePiece[50];             // 0x5CC, the pieces are the instances of this name with a number behind it
    char baseEmitter[50];           // 0x5FE
    char pieceEmitter[50];          // 0x630
    char soundName[50];             // 0x662
    char respawnSoundName[50];      // 0x694
    char respawnPartfx[50];         // 0x6C6
    S32 subType;                    // 0x6F8, ExploderSubType
    S32 pinata;                     // 0x6FC
    S32 alchemyBush;                // 0x700
    S32 splashDamage;               // 0x704, breaking it sends a blast
    S32 rhinoBreaks;                // 0x708
    S32 catapultBreaks;             // 0x70C
    S32 catapultStoneBreaks;        // 0x710
    S32 boarBreaks;                 // 0x714
    S32 emuBreaks;                  // 0x718
    S32 throneBreaks;               // 0x71C
    S32 riftBreaks;                 // 0x720
    S32 meleeBreaks;                // 0x724
    S32 projectileBreaks;           // 0x728
    S32 acornBreaks;                // 0x72C
    S32 exploderBreaks;             // 0x730
    S32 takGrenadeBreaks;           // 0x734
    S32 avatarBreaks;               // 0x738
    S32 landingBreaks;              // 0x73C
    S32 specialAttacks;             // 0x740
    S32 useAsPieceEffect;           // 0x744, one effect for each piece
    S32 hitsToBreak;                // 0x748
    S32 hitCount;                   // 0x74C
    S32 specialAttackType;          // 0x750, -1: none
    S32 spawn;                      // 0x754
    S32 spawnType;                  // 0x758
    S32 breakPending;               // 0x75C
    S32 piecesCollide;              // 0x760
    S32 piecesApplyLighting;        // 0x764
    S32 spawnFloaters;              // 0x768
    S32 riverFloatersCollide;       // 0x76C, given to the floaters
    S32 riverFloaters[5];           // 0x770, model of each floater, 0: none
    F32 riverFloaterLifespan;       // 0x784
    F32 splashRadius;               // 0x788
    F32 splashDamageAmount;         // 0x78C
    F32 breakDelay;                 // 0x790, counts down while breakPending
    F32 pieceLifeTime;              // 0x794
    S32 respawn;                    // 0x798
    S32 respawnPending;             // 0x79C
    F32 respawnTime;                // 0x7A0
    F32 respawnLeft;                // 0x7A4
    GP(CActor) spawnedActor;        // 0x7A8, set by a script; it does not respawn while there is one
    GP(BreakPiece) pieces;          // 0x7AC
    S32 intact;                     // 0x7B0
    S32 hitsLeft;                   // 0x7B4

    CExploder();                                                        // 0x800898EC
    virtual const char* GetTypeName();                                  // slot 4, 0x800929EC
    virtual ~CExploder();                                               // slot 6, 0x800899F8
    virtual void PreUpdate();                                           // slot 14, 0x8008CA94
    virtual int GetSaveSize();                                            // slot 22, 0x80092A00
    virtual int SaveRestore(void* record, int save);                      // slot 23, 0x80092A3C
    virtual void BeginStep(F32 dt);                               // slot 25, 0x8008CB30
    virtual int TryGrab(CActor* other, Contact* contact);       // slot 32, 0x8008BC84
    virtual void OnTouched(CActor* other, Contact* contact);      // slot 33, 0x8008BC8C
    virtual int HitByWeapon(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b,
                    char* xf, S32* result, int surface);                // slot 35, 0x8008C35C
    virtual int Setup();                                           // slot 45, 0x80089A88
    virtual int GetCollisionUse();                                           // slot 55, 0x8008CB64
    virtual int ReadLogJamSettings();                                   // slot 65, 0x8008AB54
    virtual int ReadRiver2Settings();                                   // slot 66, 0x8008B068
    virtual int ReadRiver3Settings();                                   // slot 67, 0x8008B57C
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x8008CBC0
};
SIZE_CHECK(CExploder, 0x7B8);
OFFSET_CHECK(CExploder, respawnPartfx, 0x6C6);
OFFSET_CHECK(CExploder, subType, 0x6F8);
OFFSET_CHECK(CExploder, meleeBreaks, 0x724);
OFFSET_CHECK(CExploder, spawn, 0x754);
OFFSET_CHECK(CExploder, splashRadius, 0x788);
OFFSET_CHECK(CExploder, pieces, 0x7AC);

// A flying piece of something broken. The type name is original, the C by analogy.
class CShatterPieces : public CRigidBody {
public:
    S32 surfaceType;                // 0x348
    F32 lifeTime;                   // 0x34C
    F32 fadeTime;                   // 0x350
    F32 timeLeft;                   // 0x354, of the life, then of the fade
    F32 age;                        // 0x358
    S32 unk_35C;                    // while set the life does not run
    S32 fading;                     // 0x360
    S32 collides;                   // 0x364
    S32 applyLighting;              // 0x368, takes the colour of the ground below
    U32 emitter;                    // 0x36C, id of an Emitter
    Vec3f scale;                    // 0x370

    CShatterPieces();
    CShatterPieces(ModelRef* model, const Vec3f& position, const Mtx33& rotation, const Vec3f& velocity, const Vec3f& spin,
                   float lifeTime, int collides, int applyLighting, float fadeTime);    // 0x800A08A0
    virtual const char* GetTypeName();                                  // slot 4, 0x800A1D0C
    virtual ~CShatterPieces();                                          // slot 6, 0x800A0A1C
    virtual int CreateInstance(ModelRef* model);                             // slot 7, 0x800A0AA0
    virtual void Step(F32 dt);                                     // slot 15, 0x800A17F0
    virtual void PostUpdate();                                           // slot 16, 0x800A1BFC
    virtual void AdjustInstanceMatrix();                                           // slot 21, 0x800A102C
    virtual void BeginStep(F32 dt);                               // slot 25, 0x800A1A84
    virtual CActor* GetActor();                               // RigidBodyInterface slot 5, 0x801832A8
    virtual int GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part); // RigidBodyInterface slot 11, 0x801832A0
};
SIZE_CHECK(CShatterPieces, 0x37C);
OFFSET_CHECK(CShatterPieces, timeLeft, 0x354);
OFFSET_CHECK(CShatterPieces, emitter, 0x36C);

extern "C" {
extern const PickupType kPickupTable[];     // the pickup table, 54 rows, the last is "none"
extern F32 gPickupBobCurve[200];               // height of a bobbing pickup over one period, -1 to 1
}

#endif
