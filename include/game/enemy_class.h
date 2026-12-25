#ifndef GAME_ENEMY_CLASS_H
#define GAME_ENEMY_CLASS_H
// CEnemy. The states and groups of the enemies are in enemy.h.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/array.h"
#include "game/fighter.h"

struct EnemyGroup;
struct EnemyPiece;

// Kinds of enemies, CEnemy::kind: the actor type minus ACTOR_TIKIMENGRUNT.
enum EnemyKind {
    ENEMY_NONE = -1,
    ENEMY_GRUNT = 0,
    ENEMY_WARRIOR = 1,
    ENEMY_SHAMAN = 2,
    ENEMY_STALKER = 3,
    ENEMY_ANGLER = 4,
    ENEMY_IMP = 5,
    ENEMY_PUFFER = 6,
    ENEMY_SPAWNER = 7,
    ENEMY_OCTOPUS = 8,
    ENEMY_SPIDER = 9,
    ENEMY_SPIDER_ANG = 10,
    ENEMY_HAPPY = 11
};

// CEnemy::phasingState. CEnemy__StartPhasing takes the opaque, the half transparent and the invisible one.
enum EnemyPhasing {
    ENEMY_OPAQUE = 0,
    ENEMY_TO_HALF = 1,
    ENEMY_HALF = 2,
    ENEMY_TO_INVISIBLE = 3,
    ENEMY_INVISIBLE = 4,
    ENEMY_TO_OPAQUE = 5
};

// The last hit that an enemy took (descriptive name).
struct EnemyHit {
    GP(CActor) by;
    S32 byAvatar;                   // 0x04, or by a piranha
    S32 byEnemy;                    // 0x08
    S32 breaksShield;               // 0x0C, ends the phasing or drops the shield; bit 8 of CAvatar::hitFlags
    S32 pushes;                     // 0x10, stronger push; bit 0x10 of CAvatar::hitFlags
    S32 strength;                   // 0x14
    S32 kind;                       // 0x18, type of the weapon
    Vec3f from;                     // 0x1C, position of the attacker
    Vec3f normal;                   // 0x28
    Vec3f point;                    // 0x34, where the weapon hit
};
SIZE_CHECK(EnemyHit, 0x40);
OFFSET_CHECK(EnemyHit, from, 0x1C);
OFFSET_CHECK(EnemyHit, point, 0x34);

// Enemy with an AI (type name as CFighter, the class name is from the natives with Enemy in their name). The settings
// have the names of the level settings, the state members are descriptive.
class CEnemy : public CFighter {
public:
    Array<GP(void)> unk_7C8;        // only made and freed, never used
    char unk_7E0[4];
    S32 flightStarted;              // 0x7E4
    F32 flightStart;                // 0x7E8, time when it began to fly (CEnemy__StartFlightClock)
    char happySpawner[0x34];        // 0x7EC, sHappySpawner
    GP(CActor) spawner;             // 0x820, the actor named happySpawner
    S32 kind;                       // 0x824, iEnemy_type
    S32 idleBehavior;               // 0x828, iIdleBehavior
    S32 alertType;                  // 0x82C, iAlertType
    F32 health;                     // 0x830, fHealth
    F32 alertDist;                  // 0x834, fAlertDist
    F32 alertDistSq;                // 0x838
    F32 nearDist;                   // 0x83C, fNearDist
    F32 nearDistSq;                 // 0x840
    F32 farDist;                    // 0x844, fFarDist
    F32 farDistSq;                  // 0x848
    F32 attackRange;                // 0x84C, fAttackRange
    F32 attackRangeSq;              // 0x850
    F32 scaleHappy;                 // 0x854, fScaleHappy
    S32 groupId;                    // 0x858, iGroupID
    S32 startInactive;              // 0x85C, bStartInactive
    S32 ranged;                     // 0x860, bRanged
    S32 spawned;                    // 0x864, made without level settings, Enemy__KillAllSpawned removes it
    S32 patrol;                     // 0x868, bPatrol
    S32 isStationary;               // 0x86C, bStationary
    S32 teleportPoints;             // 0x870, bTeleportPoints; for ENEMY_HAPPY bHappyAttacks, for a warrior: collects grunts
    S32 shield;                     // 0x874, bShield
    S32 phasing;                    // 0x878, bPhasing
    S32 randomScale;                // 0x87C, bRandomScale
    S32 wander;                     // 0x880, bWander
    F32 maxDistance;                // 0x884, fMaxDistance
    F32 settingSpeed;               // 0x888, fSpeed
    S32 phasingBehavior;            // 0x88C, iPhasingBehavior, -1 without phasing
    F32 respawnTime;                // 0x890, fRespawnTime
    S32 gunkHits;                   // 0x894, iGunkHits, or the number of helpers
    S32 phasingState;               // 0x898, EnemyPhasing
    GP(CEnemy) helpers[3];          // 0x89C
    char patrolPath[0x34];          // 0x8A8, sPatrolPath
    U32 effects[2];                 // 0x8DC, ids of Emitters
    S32 clubTrail;                  // 0x8E4, id of the attached emitter WWMaceHeadTrail
    S32 loopSounds[2];              // 0x8E8
    GP(CActor) eagle;               // 0x8F0, the spirit eagle that carries it off, or 0
    F32 swingPitch;                 // 0x8F4, swings while it hangs (CEnemy__UpdateSwing)
    F32 swingRoll;                  // 0x8F8
    F32 swingPitchRate;             // 0x8FC
    F32 swingRollRate;              // 0x900
    S32 holding;                    // 0x904, holds its target
    GP(CActor) target;              // 0x908
    Vec3f goal;                     // 0x90C
    F32 targetDistSq;               // 0x918
    F32 targetYaw;                  // 0x91C
    F32 targetTurn;                 // 0x920, its own yaw relative to targetYaw
    U32 targetAnim;                 // 0x924, animation that the target plays
    S32 state;                      // 0x928, CEnemy__SetState
    S32 prevState;                  // 0x92C
    S32 unk_930;                    // set to -1 with prevState in ENEMY_STATE_START, never read
    S32 statePhase;                 // 0x934, step inside the state
    S32 unk_938;                    // set to -1 in phase 0, never read
    S32 prevStatePhase;             // 0x93C
    S32 groupCount;                 // 0x940, how many of its group were in the same state
    S32 event;                      // 0x944
    F32 stateValue;                 // 0x948, of the state: time of the next loss of health or puff, force of the burst, a height
    union {
        GP(CEnemy) partner;         // 0x94C
        GP(SwooshGenerator) bindSwoosh; // in ENEMY_STATE_BOUND
    };
    F32 stateTime;                  // 0x950, when the state began
    Vec3f effectPos;                // 0x954
    S32 busy;                       // 0x960
    F32 busySince;                  // 0x964
    F32 busyUntil;                  // 0x968
    S32 stateLocked;                // 0x96C, CEnemy__SetState does nothing
    S32 armed;                      // 0x970
    U32 stateFlags;                 // 0x974
    Vec3f aim;                      // 0x978, CEnemy__AimAt
    F32 aimYaw;                     // 0x984
    F32 aimTurn;                    // 0x988, aimYaw relative to its own yaw
    F32 aimDistSq;                  // 0x98C
    GP(void) trails[5];             // 0x990, ids of what is attached: emitters, riders, a puffer to its victim
    char unk_9A4[0x78];
    S32 effectsShown;               // 0xA1C
    S32 moveOn;                     // 0xA20, moves with wantedSpeed
    S32 turnOn;                     // 0xA24, turns to or by wantedYaw
    S32 turnAbsolute;               // 0xA28, wantedYaw is no difference to its own yaw
    F32 wantedSpeed;                // 0xA2C
    F32 wantedYaw;                  // 0xA30
    F32 turnTime;                   // 0xA34, seconds for the turn, 0 turns at once
    EnemyHit hit;                   // 0xA38
    GP(EnemyPiece) pieces;          // 0xA78, list of the parts that flew off its body
    GP(EnemyGroup) group;           // 0xA7C, the enemies with the same groupId
    S32 shieldModel;                // 0xA80, model attached to a bone, the shield of a grunt
    Vec3f home;                     // 0xA84
    Vec3f startPos;                 // 0xA90
    Vec3f halfSize;                 // 0xA9C, of the collision box (CEnemy__SetBox)
    F32 height;                     // 0xAA8, of the centre of the box, -100 for unchanged
    GP(Vec3f) namedPoints[5];       // 0xAAC, level settings named_point_1 to named_point_5
    S32 namedPoint;                 // 0xAC0, index of the one it uses
    S32 keepMoving;                 // 0xAC4, charges or was thrown: its animation does not stop it
    S32 madeBySpawner;              // 0xAC8, CEnemy__SpawnHelper
    GP(void) eyeGlow[2];            // 0xACC, ids of the particles WoodyEyeGlow
    S32 hasEyeGlow;                 // 0xAD4, both particles exist
    S32 eyeGlowShown;               // 0xAD8
    F32 eyeGlowPhase;               // 0xADC, of the flicker

    CEnemy();                                                               // 0x800B2608
    virtual ~CEnemy();                                                      // slot 6, 0x800B273C
    virtual void UpdateModel();                                               // slot 12, 0x800B2EAC
    virtual void PreUpdate();                                               // slot 14, 0x800B2ECC
    virtual int GetSaveSize();                                                // slot 22, 0x800D7280
    virtual int SaveRestore(void* record, int save);                          // slot 23, 0x800D72BC
    virtual void BeginStep();                                   // slot 25, 0x800B3048
    virtual void Move(F32 dt);                                   // slot 26, 0x800B3068
    virtual void EndStep(F32 dt);                                   // slot 27, 0x800B3088
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 31, 0x800B3178
    virtual void OnTouched(CActor* other, Contact* contact);          // slot 33, 0x800B32F8
    virtual int HitByWeapon(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b, char* xf, S32* result,
        int surface);                                                       // slot 35, 0x800B4BC4
    virtual int Setup();                                               // slot 45, 0x800B295C
    virtual void UpdateEnvActive();                                              // slot 50, 0x800B3124
    virtual int IsDead();                                              // slot 65, 0x800B73F8
    virtual void OnPiranhaBite();                                             // slot 66, 0x800B7238
    virtual void SetOnFire();                                             // slot 67, 0x800B717C
    virtual void HandleEvent(int id, void* data, CActor* sender);           // 0x800B3318
};
SIZE_CHECK(CEnemy, 0xAE0);
OFFSET_CHECK(CEnemy, happySpawner, 0x7EC);
OFFSET_CHECK(CEnemy, health, 0x830);
OFFSET_CHECK(CEnemy, attackRange, 0x84C);
OFFSET_CHECK(CEnemy, patrol, 0x868);
OFFSET_CHECK(CEnemy, gunkHits, 0x894);
OFFSET_CHECK(CEnemy, patrolPath, 0x8A8);
OFFSET_CHECK(CEnemy, effects, 0x8DC);
OFFSET_CHECK(CEnemy, target, 0x908);
OFFSET_CHECK(CEnemy, state, 0x928);
OFFSET_CHECK(CEnemy, stateTime, 0x950);
OFFSET_CHECK(CEnemy, aim, 0x978);
OFFSET_CHECK(CEnemy, moveOn, 0xA20);
OFFSET_CHECK(CEnemy, hit, 0xA38);
OFFSET_CHECK(CEnemy, home, 0xA84);
OFFSET_CHECK(CEnemy, namedPoints, 0xAAC);
OFFSET_CHECK(CEnemy, eyeGlow, 0xACC);

#endif
