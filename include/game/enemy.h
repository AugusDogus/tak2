#ifndef GAME_ENEMY_H
#define GAME_ENEMY_H
// What the files about CEnemy (game/floater.h) share: the values of its members, its pieces, and the group of enemies with the
// same iGroupID. All names here are descriptive.
#include "port/types.h"
#include "math/color.h"
#include "math/vec.h"
#include "game/array.h"
#include "game/avatar.h"
#include "game/check.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/script.h"

class CCameraMgr;
class CShatterPieces;

// CEnemy::state and prevState. CEnemy__UpdateState runs the function of the state. The states from ENEMY_STATE_HOLD_BRIDGE to
// ENEMY_STATE_JUMP_TO_POINT, FROZEN, ATTACK_ACTOR and CATAPULT_DRIVER are set by scripts (Enemy_SetStateByName).
enum EnemyState {
    ENEMY_STATE_START = 0,
    ENEMY_STATE_IDLE = 1,
    ENEMY_STATE_ALERT = 2,
    ENEMY_STATE_ATTACK = 3,
    ENEMY_STATE_HURT = 4,
    ENEMY_STATE_DEAD = 5,               // from the last hit until it is removed or rises again
    ENEMY_STATE_RESPAWN = 6,            // a tikimen rises from its pieces
    ENEMY_STATE_APPROACH = 7,
    ENEMY_STATE_NO_PLACE = 8,           // its group has no free place around the target
    ENEMY_STATE_BACK_AWAY = 9,
    ENEMY_STATE_HELP_PARTNER = 10,      // a shaman chooses the spell for another enemy
    ENEMY_STATE_CAST = 12,              // CEnemy::event is an EnemyCast
    ENEMY_STATE_STUNNED = 13,
    ENEMY_STATE_GRAPPLED = 14,          // pulled along by a grapnel bola
    ENEMY_STATE_AFTER_ATTACK = 15,
    ENEMY_STATE_SPECIAL = 16,           // these two depend on the kind, see CEnemy__UpdateSpecial
    ENEMY_STATE_SPECIAL_END = 17,
    ENEMY_STATE_HOLD_BRIDGE = 18,
    ENEMY_STATE_JUMP_TO_POINT = 19,
    ENEMY_STATE_RAMMED = 20,            // thrown by a catapult that drove into it
    ENEMY_STATE_FOLLOW_PATH = 21,
    ENEMY_STATE_FROZEN = 22,
    ENEMY_STATE_ATTACK_ACTOR = 23,      // attacks CEnemy::partner
    ENEMY_STATE_MERV = 24,              // lifted by a MERV bola until it explodes
    ENEMY_STATE_BOUND = 25,             // tied up by a juju bola until it explodes
    ENEMY_STATE_ON_FIRE = 26,
    ENEMY_STATE_FALL = 27,
    ENEMY_STATE_CATAPULT_DRIVER = 28,
    ENEMY_STATE_CARRIED_OFF = 29,       // by the spirit eagle
    ENEMY_STATE_BOLA_STUNNED = 30       // the same as ENEMY_STATE_STUNNED
};

// CEnemy::statePhase, the step inside a state. 3 and 4 are extra steps of some states.
enum EnemyPhase {
    kPhaseStart = 0,
    kPhaseRun = 1,
    kPhaseStop = 2,                     // nothing is left to do in this state
    kPhaseEnd = 5
};

// CEnemy::stateFlags, cleared when the state changes.
enum EnemyStateFlags {
    ENEMY_HAS_BURST = 1,                // dead: its pieces are there already
    ENEMY_BURST_NOW = 2,                // dead: bursts without the usual delay, a grunt also with more force
    ENEMY_PUFFER_RISES = 4              // alert
};

// CEnemy::event in ENEMY_STATE_CAST: what the shaman does for its partner.
enum EnemyCast {
    ENEMY_CAST_SHIELD = 0,
    ENEMY_CAST_REVIVE = 3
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

// WeaponDef::type, the rows of the weapon table that enemies have or react to. EnemyHit::kind is one of them.
enum EnemyWeapon {
    kWeaponAcorn = 0x06,                // thrown by a squirrel, hurts no enemy but the shaman
    kWeaponClaws = 0x19,
    kWeaponShamanFire = 0x1A,
    kWeaponSpawner = 0x1B,
    kWeaponClub = 0x1C,
    kWeaponGunkShot = 0x1D,
    kWeaponHappyShot = 0x1E,
    kWeaponBola = 0x24,
    kWeaponBindBola = 0x26,             // the juju bola
    kWeaponGrapnelBola = 0x27,
    kWeaponMervBola = 0x28,
    kWeaponThwarkThrow = 0x29,
    kWeaponThwarkShot = 0x2A,
    kWeaponThwarkCharged = 0x2B,
    kWeaponThwarkThrow2 = 0x2C,
    kWeaponGroundBlow = 0x32,           // only as AreaAttackEvent::kind
    kWeaponEgg = 0x36,                  // also stands for every blast
    kWeaponOctopus = 0x4A,
    kWeaponSpiderShot = 0x4B,
    kWeaponSpiderAnglerShot = 0x4C,
    kWeaponJaguar = 0x54,               // of the avatar, kills at once
    kWeaponPiranha = 0x55,
    kWeaponSkull = 0x62                 // kills at once
};

// CFighter::weaponPart: the part of the body that hits or shoots, the ones of enemies. Weapon__GetBone finds the bone.
enum EnemyWeaponPart {
    kPartHandLeft = 0,
    kPartHandRight = 1,
    kPartClub = 12,
    kPartJaw = 13,
    kPartBicepLeft = 17,
    kPartFootLeft = 20,
    kPartNeck3 = 21,
    kPartNeck6 = 22,
    kPartTail = 23
};

// Animations of an avatar that hits something, CEnemy::targetAnim. What comes off the victim flies to the side that fits the blow.
enum AvatarSwing {
    AVATAR_SWING_RIGHT = 0x3E01,
    AVATAR_SWING_LEFT = 0x3E02,
    AVATAR_SWING_UP = 0x3E04
};

// ts_Actor::scriptFlags of a mover: stands on something, set and cleared with CMover::onGround.
enum { kScriptOnGround = 0x10000000 };

// Piece of a burst enemy. The pieces gather again when a tikimen rises (ENEMY_STATE_RESPAWN).
struct EnemyPiece {
    GP(CShatterPieces) body;
    GP(EnemyPiece) next;
    F32 pullTime;                       // 0x08, from then on it is drawn to the enemy at full speed
};
SIZE_CHECK(EnemyPiece, 0xC);

// Place of an enemy in its group.
struct EnemyGroupMember {
    GP(CEnemy) enemy;
    S32 state;                          // 0x04, copies of the members of the enemy
    S32 statePhase;                     // 0x08
    S32 nextState;                      // 0x0C, state that it gets at the time `until`, -1 for none
    F32 since;                          // 0x10, game time at which the state began
    F32 until;                          // 0x14, -1 for none
};
SIZE_CHECK(EnemyGroupMember, 0x18);

// The cells and the two lists after them have no known user.
struct EnemyGroupCell {
    Vec3f unk_0;
    S32 unk_C[3];
};
struct EnemyGroupItem {
    S32 unk_0[5];
};

// The enemies with the same CEnemy::groupId.
struct EnemyGroup {
    enum { kNumAttackPoints = 4 };

    S32 id;
    Array<EnemyGroupMember> members;    // 0x04
    Vec3f attackPoints[kNumAttackPoints];   // 0x1C, 2 units from the avatar: -z, +z, -x, +x
    GP(CEnemy) attackers[kNumAttackPoints]; // 0x4C, the enemy that has reserved the point
    Vec3f positionSum;                  // 0x5C, of the members when they joined
    S32 unk_68;                         // starts at 1
    F32 updateTime;                     // 0x6C, game time of the last update
    EnemyGroupCell unk_70[900];
    Array<EnemyGroupItem> unk_54D0;
    Array<EnemyGroupItem> unk_54E8;

    EnemyGroup(int id);                                                     // 0x800D7EB4
    ~EnemyGroup();                                                          // 0x800D7FA4
};
SIZE_CHECK(EnemyGroup, 0x5500);
OFFSET_CHECK(EnemyGroup, attackPoints, 0x1C);
OFFSET_CHECK(EnemyGroup, attackers, 0x4C);
OFFSET_CHECK(EnemyGroup, updateTime, 0x6C);
OFFSET_CHECK(EnemyGroup, unk_54D0, 0x54D0);

extern "C" {
extern Array<GP(EnemyGroup)> gEnemyGroups;  // all groups
extern F32 gEnemyFallLimit;             // an enemy that is this far below its home has fallen off: 250, in the arena 50
extern S32 lbl_80405F88;                // random seed
extern U32 lbl_80405708;                // event groups that hear of the removal of an ignored actor
extern U8 lbl_804050C4;                 // bone "brow" of the grunts, between the glowing eyes
extern Color lbl_804050CC;              // colour of an eye glow that is off
extern Color lbl_804050D0;              // and of one that is on

// An emitter is held as an id. The third argument is a velocity, the fourth an acceleration.
U32 CreateEmitter(const char* name, const Vec3f* pos, const Vec3f* vel, const Vec3f* accel, int, int, int, int, int)
    asm("ParticleEmitter__Create");
int KillEmitter(U32 emitter) asm("ParticleEmitter__Kill");
int PlaySoundOn(const char* name, CActor* actor, S32* handle) asm("Sfx__Play3DDefault");    // with the default volume and pitch
int SetParticleColor(U32 particle, Color color) asm("Particle__SetOwnedColor");
void ShakeCamera(float amplitude, float speed, float time, float near, float far, CCameraMgr* camera, Vec3f pos)
    asm("CCameraMgr__ShakeFrom");
unsigned AnimationFrame(const AnimPlayer* player) asm("AnimPlayer__GetFrame");
CAvatar* NearestAvatar(Vec3f pos) asm("FindNearestAvatar");
PathManager* GetPathManager() asm("GetPathMgr");
Path* FindPath(PathManager* paths, const char* name, int groups) asm("PathManager__FindPath");
}

// Spawns the particles of an effect. A macro, since a function would load the constants in another order.
#define SpawnEffect(name, pos) ParticleEffect__Spawn(name, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0)

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)

// The target of an enemy is always an avatar.
static inline CAvatar* TargetAvatar(const CEnemy* self) { return (CAvatar*)(CActor*)self->target; }

// Label of the animation that an actor plays.
static inline int CurrentAnim(const CActor* actor) { return actor->ts->threads[TS_THREAD_ANIM]->label; }

// Two tests of the same member side by side are merged into one range test, unless one of them goes through these.
static inline int State(const CEnemy* enemy) { return enemy->state; }
static inline int Kind(const CEnemy* enemy) { return enemy->kind; }

// No collision between an enemy and an actor until something else is ignored; 0 for none.
static inline void IgnoreActor(CEnemy* self, ActorInterface* other)
{
    self->ignoreInterface = other;
    if (self->ignoreInterface) {
        self->ignoreActor = self->ignoreInterface->ActorInterface_v05();
        self->ignoredActor = self->ignoreInterface->ActorInterface_v05();
        if (lbl_80405708) self->ignoredActor->deathEvents |= lbl_80405708;
    } else {
        self->ignoreActor = 0;
        self->ignoredActor = 0;
    }
}

static inline int AsBool(int value) { int r = 0; if (value) r = 1; return r; }

// Ends an effect of the enemy, if there is one.
static inline void RemoveEffect(U32& emitter)
{
    if (emitter) {
        KillEmitter(emitter);
        emitter = 0;
    }
}

static inline void SetVel(CActor* actor, const Vec3f& vel) { actor->vel = vel; }

// Nothing goes on in the state until the animation that was started sends its event (kAnimDone), which clears busy.
static inline void WaitForAnimation(CEnemy* self)
{
    self->busy = 1;
    self->busySince = gTime.prevTime;
}

#endif
