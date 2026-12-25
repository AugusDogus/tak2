// CEnemy, the parts that all kinds share: the update of each frame, contacts, events and hits, the level settings, the view of
// the target, the weapon with its trail, the shield, and the groups.
#define OWNS_800B2ECC
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/array.h"
#include "game/avatar.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/missile.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"

// CEnemy::state, the ones that are used here. HoldBridge, Freeze, JumpToPoint, CatapultDriver and Idle are commands of the
// scripts (Enemy_SetStateByName), the other names are descriptive.
enum EnemyState {
    kEnemyStateNone = 0,
    kEnemyStateIdle = 1,
    kEnemyStateAttack = 3,
    kEnemyStateHurt = 4,
    kEnemyStateDead = 5,
    kEnemyStateRespawn = 6,
    kEnemyStateCharge = 0xE,
    kEnemyStateHoldBridge = 0x12,
    kEnemyStateJumpToPoint = 0x13,
    kEnemyStateThrown = 0x14,           // by a catapult
    kEnemyStatePatrol = 0x15,
    kEnemyStateFreeze = 0x16,
    kEnemyStateMerv = 0x18,             // floats after the hit of a MERV shot
    kEnemyStateCatapultDriver = 0x1C,
    kEnemyStateCarriedOff = 0x1D        // by the spirit eagle
};

// Rows of the weapon table (WeaponDef::type). The names are descriptive.
enum EnemyWeapon {
    kWeaponClaws = 0x19,
    kWeaponShamanFire = 0x1A,
    kWeaponSpawner = 0x1B,
    kWeaponClub = 0x1C,
    kWeaponGunkShot = 0x1D,
    kWeaponHappyShot = 0x1E,
    kWeaponOctopus = 0x4A,
    kWeaponSpiderShot = 0x4B,
    kWeaponSpiderAnglerShot = 0x4C,
    kWeaponJaguar = 0x54                // of the avatar, kills at once
};

// ts_Actor::scriptFlags of event 0x20059, which the animations of an enemy send to it.
enum EnemyAnimEvent {
    kAnimMove = 0x2,
    kAnimStopMoving = 0x4,
    kAnimTurn = 0x8,
    kAnimStopTurning = 0x10,
    kAnimWeaponOn = 0x20,
    kAnimWeaponOff = 0x40,
    kAnimDone = 0x100,
    kAnimSpiderReload = 0x200,
    kAnimSpiderReloadEnd = 0x400
};

// Argument of CEnemy__StartPhasing.
enum { kPhasingSolid = 0, kPhasingHalf = 2 };

// Data of event 0x200D1: up to five enemies closer than range to position put themselves into found.
struct GatherTargets {
    Vec3f position;
    F32 range;
    GP(CActor) ignore;          // 0x10
    GP(CActor) found[5];        // 0x14
};
SIZE_CHECK(GatherTargets, 0x28);

struct EnemyGroupMember {
    GP(CEnemy) enemy;
    char unk_4[0x14];
};
SIZE_CHECK(EnemyGroupMember, 0x18);

// The enemies with the same iGroupID.
struct EnemyGroup {
    S32 id;
    Array<EnemyGroupMember> members;    // 0x04
    char unk_1C[0x54E4];

    EnemyGroup(int id);
    ~EnemyGroup();
};
SIZE_CHECK(EnemyGroup, 0x5500);

// Piece that came off an enemy, in the list at 0xA78.
struct EnemyPiece {
    GP(CActor) body;
    GP(EnemyPiece) next;
    F32 time;                   // 0x08
};

#define EAGLE(enemy) OFF(GP(CActor), enemy, 0x8F0)          // the spirit eagle that carries the enemy off, or 0
#define PIECES(enemy) OFF(GP(EnemyPiece), enemy, 0xA78)

extern "C" {
extern char gAttrReader[];              // reader of the level settings
extern F32 gEnemyFallLimit;                // how far an enemy may fall below its home: 250, in the arena 50
extern S32 lbl_80405F88;                // random seed
extern U32 lbl_80405708;                // event groups that hear of the removal of an ignored actor
extern S32 lbl_80407084;                // result of a contact: ignored
extern S32 lbl_80407094;                // result of a contact: resolved
extern Vec3f lbl_803D6148;              // forward
extern Vec3f lbl_803D613C;              // zero
extern Array<GP(EnemyGroup)> gEnemyGroups;  // all groups

int SpawnEffect(const char* name, const Vec3f* pos, const Vec3f* dir, const F32* scale, int, float, float, int, float, float, int, int,
    int, int) asm("ParticleEffect__Spawn");
U32 CreateEmitter(const char* name, const Vec3f* pos, int, const Vec3f* vel, int, int, int, int, int) asm("ParticleEmitter__Create");
int KillEmitter(U32 emitter) asm("ParticleEmitter__Kill");
int PlaySoundOn(const char* name, CActor* actor, int) asm("Sfx__Play3DDefault");
int PlaySoundAt(const char* name, const Vec3f* pos, int) asm("Sfx__Play3DAtPos");
CAvatar* NearestAvatar(Vec3f pos) asm("FindNearestAvatar");
PathManager* GetPathManager() asm("GetPathMgr");
Path* FindPath(PathManager* paths, const char* name, int groups) asm("PathManager__FindPath");
Vec3f* FindNamedPoint(LoadContext* data, const char* name, int) asm("NamedPoint__FindByName");
int CountKind(EnemyGroup* group, int kind) asm("EnemyGroup__CountKind");
int CountInState(EnemyGroup* group, int state, int kind) asm("EnemyGroup__CountInState");      // kind -1: any
void UpdateGroup(EnemyGroup* group) asm("EnemyGroup__Update");
void AddMember(EnemyGroup* group, CEnemy* enemy) asm("EnemyGroup__AddMember");
void RemoveMember(EnemyGroup* group, CEnemy* enemy) asm("EnemyGroup__RemoveMember");

void CEnemy__TurnToward(CEnemy* self, const Vec3f& point);
void CEnemy__UpdateTarget(CEnemy* self);
void CEnemy__GetAimPoint(CEnemy* self, Vec3f* out);
void CEnemy__TakeWeapon(CEnemy* self);
void CEnemy__StopClubTrail(CEnemy* self);
void CEnemy__StartWeapon(CEnemy* self);
void CEnemy__StopWeapon(CEnemy* self);
int CEnemy__HasShield(CEnemy* self);
EnemyGroup* EnemyGroup__Find(int id);
void EnemyGroup__Unlist(CEnemy* self, int id);
void CEnemy__JoinGroup(CEnemy* self);
void CEnemy__LeaveGroup(CEnemy* self);
}

// Two tests of the same member side by side would be merged into one range test.
static inline int State(const CEnemy* enemy) { return enemy->state; }
static inline int Kind(const CEnemy* enemy) { return enemy->kind; }
static inline int PhasingState(const CEnemy* enemy) { return enemy->phasingState; }

void CEnemy::Actor_v14()
{
    CFighter::Actor_v14();
    if (!envActive) {
        if (unk_A1C) CEnemy__HideEffects((char*)this);
        return;
    }
    if (!unk_A1C && state != kEnemyStateDead && state != kEnemyStateRespawn) CEnemy__ShowEffects((char*)this);
    if (group) UpdateGroup(group);
    if (percentSubmerged > 0.5f) CEnemy__SetState(this, kEnemyStateDead);
    if (state != kEnemyStateNone) {
        // Fell off the level. In a group with a living shaman it dies at home, where the shaman can bring it back.
        Vec3f* start = &home;
        Vec3f* place = &this->CActor::pos;
        if (start->y - place->y > gEnemyFallLimit) {
            if (group) {
                int shamans = CountKind(group, ENEMY_SHAMAN);
                int alive = shamans - CountInState(group, kEnemyStateDead, ENEMY_SHAMAN);
                if (alive > 0) {
                    *place = *start;
                    CEnemy__SetState(this, kEnemyStateDead);
                } else {
                    CActor__MarkForDeath(this, 0.0f);
                }
            } else {
                CActor__MarkForDeath(this, 0.0f);
            }
        }
    }
    if (!startInactive) {
        CEnemy__UpdateState((char*)this);
        CEnemy__ApplyMovement((char*)this);
    }
    CEnemy__UpdatePhasing((char*)this);
}

void CEnemy::Protagonist_v25(F32 dt) { CMover::Protagonist_v25(dt); }

void CEnemy::Protagonist_v26(F32 dt) { CMover::Protagonist_v26(dt); }

static inline int Bool(int value)
{
    int result = 0;
    if (value) result = 1;
    return result;
}

void CEnemy::Protagonist_v27(F32 dt)
{
    CMover::Protagonist_v27(dt);
    int grounded = 0;
    if (onGround || !(percentSubmerged <= 0.05)) grounded = 1;
    ts_SetVarInt(ts, TS_THREAD_ANIM, "onGround", Bool(grounded));
    if (kind == ENEMY_GRUNT && eyeGlowOn) CEnemy__UpdateEyeGlow((char*)this);
}

// A dead enemy stays awake, except in phase 1 of its death.
void CEnemy::Simple_v50()
{
    int awake = 1;
    if (state == kEnemyStateDead && statePhase != 1) {
        if (!envActiveLocked) {
            envActive = awake;
            CSimple__UpdateCollisionMask(this);
        }
    } else
        CSimple::Simple_v50();
}

// Puffers do not push each other, they only move 0.001 apart.
int CEnemy::Protagonist_v31(CActor* other, Contact* contact, int arg)
{
    if (kind == ENEMY_PUFFER && IsType(other, kClass_Enemy) && ((CEnemy*)other)->kind == ENEMY_PUFFER) {
        Vec3f point;
        Vec3f normal;
        float back, front;
        if (!Contact__GetPlane(contact, &point, &normal)) return lbl_80407084;
        Contact__GetDepths(contact, &point, &normal, &back, &front);
        float step = 0.001f;
        if (this == contact->b) Negate(normal);
        CActor::pos += normal * step;
        return lbl_80407094;
    }
    return CMover::Protagonist_v31(other, contact, arg);
}

void CEnemy::Protagonist_v33(CActor* other, Contact* contact) { CMover::Protagonist_v33(other, contact); }

// No collision with other until something else is ignored.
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

static inline void SetVel(CActor* actor, const Vec3f& vel) { actor->vel = vel; }

// The number of helpers is in gunkHits.
static inline void RemoveHelper(CEnemy* self, int i)
{
    for (; i < self->gunkHits; i++) {
        if (i == self->gunkHits - 1) self->helpers[i] = 0;
        else self->helpers[i] = self->helpers[i + 1];
    }
    self->gunkHits--;
}

void CEnemy::HandleEvent(int id, void* data, CActor* from)
{
    Vec3f v, away;
    F32 f;
    int i;
    CSimple* sender = (CSimple*)from;
    switch ((U32)id & 0xFFFF) {
    case 0x101:         // the avatar puts on a guise: the boar makes a phasing spider solid
        if (phasing && phasingState && kind == ENEMY_SPIDER && *(S32*)data == AVATAR_ITEM_BOAR) CEnemy__StartPhasing(this, kPhasingSolid);
        break;
    case 0x37:          // it hit the avatar
        switch (kind) {
        case ENEMY_WARRIOR: case ENEMY_SPAWNER: case ENEMY_OCTOPUS:
            if (sender && IsType(sender, kClass_Avatar)) event = 1;
            break;
        case ENEMY_ANGLER:
            PlaySoundOn("angler_hit_tak", this, 0);
            break;
        case ENEMY_SPIDER:
            if (state == kEnemyStateAttack) PlaySoundOn("spider_hit_tak", this, 0);
            break;
        case ENEMY_SPIDER_ANG:
            if (state == kEnemyStateAttack) PlaySoundOn("spiderAngler_hit_tak", this, 0);
            break;
        case ENEMY_STALKER:
            PlaySoundOn("stalker_hit_tak", this, 0);
            break;
        }
        break;
    case 0x27: {        // rammed by a catapult
        Vec3f ramVel, dir;
        if (state == kEnemyStateThrown) break;
        if (gWorld->setup->level == LEVEL_ARENA) break;
        if (!sender || !IsType(sender, kClass_Catapult)) break;
        unk_AC4 = 1;
        envActive = 1;
        envActiveLocked = 1;
        CSimple__UpdateCollisionMask(this);
        CEnemy__TurnToward(this, Vec3f(sender->CActor::pos));
        ramVel = sender->vel;
        wantedYaw = aimYaw;
        unk_A34 = 0.0f;
        wantedSpeed = -10.0f;
        moveOn = 0;
        turnOn = 1;
        unk_A28 = 1;
        dir = Pos() - sender->Pos();
        dir.Normalize();
        dir *= ramVel.Length() * 1.5f;
        SetY(dir, 10.0f);
        CActor::pos = CActor::pos + dir * gTime.dt;
        SetVel(this, dir);
        health -= 0.5f;
        if (health > 0.0f) CEnemy__SetState(this, kEnemyStateThrown);
        else CEnemy__SetState(this, kEnemyStateDead);
        break;
    }
    case EVENT_GO:
        if (startInactive) {
            startInactive = 0;
            Actor_v11(0);
            CProtagonist__EnableCollision(this);
            CEnemy__AttachJointEffects(this, 0);
            CSimple__AddShadow(this, 0.5f, 0.8f);
        }
        if (patrol && kind == ENEMY_WARRIOR) CEnemy__SetState(this, kEnemyStatePatrol);
        break;
    case EVENT_BLAST: {
        BlastEvent* blast = (BlastEvent*)data;
        if (blast->kind == 4 && sender->actorType == ACTOR_EXPLODINGBARREL) blast->kind = 1;
        CEnemy__HandleBlast(this, data);
        break;
    }
    case EVENT_FALL_DEATH:
        if (kind == ENEMY_PUFFER || kind == ENEMY_HAPPY) break;
        if (group) {
            int shamans = CountKind(group, ENEMY_SHAMAN);
            int alive = shamans - CountInState(group, kEnemyStateDead, ENEMY_SHAMAN);
            if (alive > 0) {
                CActor::pos = home;
                CEnemy__SetState(this, kEnemyStateDead);
                break;
            }
        }
        CActor__MarkForDeath(this, 5.0f);
        CEnemy__SetState(this, kEnemyStateDead);
        break;
    case EVENT_ACTOR_REMOVED:
        for (i = 0; i < gunkHits; i++) {
            if (helpers[i] == sender) RemoveHelper(this, i);
        }
        break;
    case 0x12F: {       // a piranha is near
        TargetSearch* search = (TargetSearch*)data;
        if (state == kEnemyStateRespawn || State(this) == kEnemyStateDead) break;
        if (ts->flags & 1) break;
        if (kind == ENEMY_GRUNT && (state == 0x10 || State(this) == 0x11)) break;
        away = Pos() - search->position;
        f = LenSq(away);
        hit.from = search->position;
        away.Normalize();
        hit.normal = away;
        if (!(f >= search->bestDistanceSq + 0.5f)) {
            if (kind == ENEMY_HAPPY) {
                if (!(f >= 1.0f)) Fighter_v67();
            } else
                Fighter_v67();
        }
        break;
    }
    case 0x12E:         // a piranha looks for prey
        if (state == kEnemyStateDead) break;
        if (ts->flags & 1) break;
        if (phasingState == 4 || PhasingState(this) == 3) break;
        if (state == kEnemyStateRespawn) break;
        if (kind == ENEMY_GRUNT && (state == 0x11 || State(this) == 0x10)) break;
        if (unk_7C4 >= unk_7C0) break;
        TargetSearch__Consider(data, this);
        break;
    case 0xE2:          // bolas look for a target
        switch (state) {
        case kEnemyStateDead: case kEnemyStateRespawn: case kEnemyStateCharge: case kEnemyStateMerv: case 0x19:
        case kEnemyStateCarriedOff: case 0x1E:
            break;
        default:
            if (phasingState == 0) TargetSearch__Consider(data, this);
            break;
        }
        break;
    case 0xD1:
        switch (state) {
        case kEnemyStateDead: case kEnemyStateRespawn: case kEnemyStateCarriedOff:
            break;
        default: {
            GatherTargets* gather = (GatherTargets*)data;
            if (phasingState != 0) break;
            if (gather->ignore == this) break;
            away = Pos() - gather->position;
            f = away.x * away.x + away.z * away.z;
            if (!(f >= gather->range * gather->range)) {
                for (int i = 0; i <= 4; i++) {
                    if (gather->found[i] == 0) {
                        gather->found[i] = this;
                        break;
                    }
                }
            }
            break;
        }
        }
        break;
    case EVENT_ACTIVATE:
        if (kind == ENEMY_HAPPY && state == 0x15) busy = 0;
        break;
    case EVENT_AREA_ATTACK:
        if (state == kEnemyStateDead || State(this) == kEnemyStateRespawn || state == kEnemyStateNone ||
            State(this) == kEnemyStateHurt)
            break;
        CEnemy__HandleAreaAttack(this, data);
        break;
    case EVENT_FIND_TARGET:
        if (state == kEnemyStateDead) break;
        if ((ts->flags & 1) && kind == ENEMY_SHAMAN) break;
        if (FindTargetEvent__TestActor(data, this)) ((FindTargetEvent*)data)->found = this;
        break;
    case 0x59:          // from its animations
        switch (ts->scriptFlags & 0xFFFFFF) {
        case kAnimMove:
            moveOn = 1;
            break;
        case kAnimStopMoving:
            if (unk_AC4 == 0) {
                v.Set(0.0f, 0.0f, 0.0f);
                CMover__MoveForward(this, 0.0f);
                vel = v;
            }
            moveOn = 0;
            break;
        case kAnimTurn:
            turnOn = 1;
            break;
        case kAnimStopTurning:
            CSimple__RotateToYAngleRelative(this, 0.0f, 0.0f, 0.0f);
            turnOn = 0;
            break;
        case kAnimWeaponOn:
            CEnemy__StartWeapon(this);
            break;
        case kAnimWeaponOff:
            CEnemy__StopWeapon(this);
            break;
        case kAnimDone:
            busy = 0;
            break;
        case kAnimSpiderReload: {
            int head = CActor__GetBoneMatrixAlt(this, "head");
            Vec3f mouth;
            ZeroVec(mouth);
            SetY(mouth, 0.6f);
            SetZ(mouth, 0.2f);
            mouth = mouth * Rot();
            mouth += CActor__GetBonePos(this, head);
            PlaySoundAt("spider_reload", &mouth, 0);
            Vec3f up;
            ZeroVec(up);
            SetY(up, 3.0f);
            effects[0] = CreateEmitter("SpiderShot", &mouth, 0, &up, 0, 0, 1, 0, -1);
            SpawnEffect("BarrelExp", &mouth, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            break;
        }
        case kAnimSpiderReloadEnd:
            if (effects[0]) {
                KillEmitter(effects[0]);
                effects[0] = 0;
            }
            break;
        }
        break;
    case 0xD9: {        // data: F32 damage. The direction to the sender is not used.
        Vec3f dir = sender->Pos() - box.Pos();
        if (!Normalize(dir)) dir = lbl_803D6148;
        health -= *(F32*)data;
        ZeroVec(effectPos);
        CEnemy__SetState(this, kEnemyStateHurt);
        break;
    }
    case 0xC8:          // smashed by a gate
        IgnoreActor(this, sender);
        PlaySoundAt("bamboo_gate_smash", &this->CActor::pos, 0);
        SpawnEffect("BarrelExp", box.pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        hit.by = 0;
        if (kind == ENEMY_SHAMAN) CEnemy__SetState(this, 0x11);
        else CEnemy__SetState(this, kEnemyStateDead);
        break;
    case 0x13E:         // the spirit eagle looks for prey
        if (EAGLE(this)) break;
        switch (state) {
        case kEnemyStateNone: case kEnemyStateDead: case kEnemyStateRespawn: case kEnemyStateCharge: case kEnemyStateHoldBridge:
        case kEnemyStateJumpToPoint: case kEnemyStateFreeze: case kEnemyStateMerv: case 0x19: case kEnemyStateCatapultDriver:
            return;
        case 0x10: case 0x11:
            switch (kind) {
            case ENEMY_GRUNT: case ENEMY_ANGLER: case ENEMY_PUFFER:
                return;
            }
            break;
        }
        TargetSearch__Consider(data, this);
        break;
    case 0x140:         // the eagle has it: everything it does ends
        CActor__StopAnimationById(this, -1, 0);
        Instance__SetScriptPaused(ts, 1, -1);
        ZeroVec(v);
        vel = v;
        moveOn = 0;
        turnOn = 0;
        unk_A28 = 0;
        if (phasing) CEnemy__StartPhasing(this, kPhasingSolid);
        if (effects[0]) KillEmitter(effects[0]);
        if (effects[1]) KillEmitter(effects[1]);
        effects[0] = 0;
        effects[1] = 0;
        CEnemy__StopClubTrail(this);
        if (group) {
            EnemyGroup__ReleaseAttackPoint(group, this);
            CEnemy__LeaveGroup(this);
        }
        if (loopSounds[0]) SfxLoop__Stop(&loopSounds[0]);
        CProtagonist__DisableCollision(this);
        CSimple__DestroyShadow(this);
        CEnemy__SetState(this, kEnemyStateCarriedOff);
        switch (kind) {
        case ENEMY_WARRIOR:
            // Its helpers fall off to the back.
            if (gunkHits > 0) {
                for (i = 0; i < 5; i++) {
                    if (trails[i]) {
                        Attacher__FreeById(trails[i]);
                        trails[i] = 0;
                    }
                }
                do {
                    gunkHits--;
                    CEnemy* helper = helpers[gunkHits];
                    CActor__StartAnimation(helper, 0x1600, 1, 0, 0);
                    AnimPlayer__SetRate((char*)&helper->ts->players[0], 1.0f);
                    helper->rot.Assign(rot);
                    Vec3f push;
                    ZeroVec(push);
                    SetY(push, 3.0f);
                    SetZ(push, -3.0f);
                    push.x = RandRange(&lbl_80405F88, -3.0f, 3.0f);
                    push = push * helper->Rot();
                    SetVel(helper, push);
                } while (gunkHits > 0);
            }
            break;
        case ENEMY_GRUNT:
            CEnemy__HideEffects((char*)this);
            break;
        case ENEMY_SHAMAN:
            CEnemy__HideEffects((char*)this);
            break;
        case ENEMY_PUFFER:
            // It lets go of the head of the avatar.
            if (holding) {
                ((CAvatar*)(CActor*)target)->headScale = 1.0f;
                ((CAvatar*)(CActor*)target)->headScaleRest = 1.0f;
                ((CAvatar*)(CActor*)target)->held = 0;
                holding = 0;
                if (trails[0]) Attacher__FreeById(trails[0]);
            }
            break;
        case ENEMY_STALKER: case ENEMY_ANGLER: case ENEMY_IMP: case ENEMY_SPAWNER: case ENEMY_OCTOPUS: case ENEMY_SPIDER:
        case ENEMY_SPIDER_ANG: case ENEMY_HAPPY:
            break;
        }
        CEnemy__GetAimPoint(this, &away);
        v = EAGLE(this)->vel;
        v.Normalize();
        f = 7.0f;
        SpawnEffect("saEagleGrab", &away, &v, &f, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        // The script of the eagle owns the emitter.
        effects[0] = CreateEmitter("saEagleGrabTrail", &this->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
        ts_SetVarInt(EAGLE(this)->ts, TS_THREAD_AI, "hEmitterTarget", effects[0]);
        effects[0] = 0;
        break;
    case 0x13D:         // the eagle comes for it
        EAGLE(this) = sender;
        break;
    case 0x141:
        EAGLE(this) = 0;
        break;
    case 0x39:          // in Hotfoot Rift these kinds start again at home
        if (kind == ENEMY_SPAWNER || Kind(this) == ENEMY_OCTOPUS || kind == ENEMY_PUFFER) {
            if (gWorld->setup->level == LEVEL_ST2RWC) {
                moveOn = 0;
                vel = lbl_803D613C;
                CActor::pos = home;
                CEnemy__SetState(this, kEnemyStateIdle);
                Actor_v20();
                Actor_v17();
                if (envActiveLocked) envActiveLocked = 0;
            }
            if (kind == ENEMY_PUFFER && (holding || unk_AC8)) {
                CFighter__EnableWeapon(this, 0);
                CEnemy__SetState(this, kEnemyStateDead);
            }
        }
        if (kind == ENEMY_SPAWNER) CEnemy__RemoveHelpers((char*)this);
        break;
    default:
        CSimple::HandleEvent(id, data, from);
        break;
    }
}

// Hit by a weapon. The state, the weapon, the attacker, the shield and the phasing may each take the hit; otherwise the enemy
// is hurt.
int CEnemy::Protagonist_v35(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b, char* xf, S32* result, int surface)
{
    Vec3f unused;       // takes room on the stack
    char* self = (char*)this;
    CEnemy__RecordHit(self, (char*)by, normal, point, (char*)weapon);
    if (EAGLE(this)) return 1;
    if (hit.kind == kWeaponJaguar && state != kEnemyStateDead && state != kEnemyStateRespawn) {
        if (phasing && phasingState) CEnemy__StartPhasing(this, kPhasingSolid);
        health = 0.0f;
        CEnemy__SetState(this, kEnemyStateDead);
        stateFlags |= 2;
        return 1;
    }
    if (CEnemy__ReactByState(self)) return 1;
    if (CEnemy__ReactToWeapon(self)) return 1;
    if (IsType(by, kClass_Enemy)) {
        if (CEnemy__ReactToEnemy(self, (char*)by)) return 1;
    }
    if (IsType(by, kClass_Avatar)) {
        if (CEnemy__ReactToAvatar(self)) return 1;
    }
    if (CEnemy__HasShield(this)) {
        if (CEnemy__BlockWithShield(self, point, normal)) return 1;
    }
    if (CEnemy__IsPhased(self)) return 1;
    if (kind == ENEMY_SPIDER && ((CAvatar*)(CActor*)target)->inventory->guise != AVATAR_ITEM_BOAR) CEnemy__StartPhasing(this, kPhasingHalf);
    CEnemy__StopWeapon(this);
    if (busy) busy = 0;
    CEnemy__SetState(this, kEnemyStateHurt);
    CEnemy__SetPhase(this, 0);
    return 1;
}

// Level settings. One that is missing leaves the member as it is.
#define READ_INT(name, member) { int v = Attr__ReadInt(gAttrReader, name, name); if (v != 0x7FFFFFFF) member = v; }
#define READ_BOOL(name, member) { int v = Attr__ReadInt(gAttrReader, name, name); if (v != 0x7FFFFFFF) member = v ? 1 : 0; }
#define READ_FLOAT(name, member) { float v = Attr__ReadFloat(gAttrReader, name, name); if (v != 3.39e38f) member = v; }
#define READ_STRING(name, member) { char* v = Attr__ReadString(gAttrReader, name, name); if (v) strcpy(member, v); }
#define READ_POINT(name, member) \
    { char* v = Attr__ReadString(gAttrReader, name, "named_point_1"); if (strcmp(v, "")) member = FindNamedPoint(&gDataPath, v, 0); }

extern "C" {
// Sets the enemy up: the values of its kind, then the level settings. One that was not placed in a level has no settings.
void CEnemy__ReadSettings(CEnemy* self)
{
    CEnemy__SetDefaultSettings(self);
    if (self->hasAttributes) {
        fn_801E1DF8(gAttrReader, self->readerArg0, self->readerArg1);
        READ_INT("iEnemy_type", self->kind)
        READ_INT("iIdleBehavior", self->idleBehavior)
        READ_INT("iAlertType", self->alertType)
        READ_FLOAT("fAlertDist", self->alertDist)
        READ_FLOAT("fNearDist", self->nearDist)
        READ_FLOAT("fFarDist", self->farDist)
        READ_FLOAT("fAttackRange", self->attackRange)
        READ_FLOAT("fHealth", self->health)
        READ_INT("iGroupID", self->groupId)
        READ_BOOL("bRanged", self->ranged)
        READ_BOOL("bPatrol", self->patrol)
        READ_BOOL("bStationary", self->isStationary)
        READ_BOOL("bStartInactive", self->startInactive)
        READ_BOOL("bShield", self->shield)
        READ_BOOL("bTeleportPoints", self->teleportPoints)
        READ_BOOL("bPhasing", self->phasing)
        READ_BOOL("bRandomScale", self->randomScale)
        READ_BOOL("bWander", self->wander)
        READ_FLOAT("fMaxDistance", self->maxDistance)
        READ_FLOAT("fSpeed", self->settingSpeed)
        READ_FLOAT("fScaleHappy", self->scaleHappy)
        self->alertDistSq = self->alertDist * self->alertDist;
        self->nearDistSq = self->nearDist * self->nearDist;
        self->farDistSq = self->farDist * self->farDist;
        self->attackRangeSq = self->attackRange * self->attackRange;
        self->effects[0] = 0;
        self->effects[1] = 0;
        self->gunkHits = 0;
        for (int i = 0; i < 3; i++) self->helpers[i] = 0;
        self->respawnTime = 0.0f;
        self->phasingState = 0;
        self->unk_864 = 0;
        if (self->phasing)
            self->phasingBehavior = Attr__ReadInt(gAttrReader, "iPhasingBehavior", "iPhasingBehavior");
        else
            self->phasingBehavior = -1;
        if (self->teleportPoints && self->kind != ENEMY_WARRIOR) {
            for (int i = 0; i < 5; i++) self->namedPoints[i] = 0;
            READ_POINT("named_point_1", self->namedPoints[0])
            READ_POINT("named_point_2", self->namedPoints[1])
            READ_POINT("named_point_3", self->namedPoints[2])
            READ_POINT("named_point_4", self->namedPoints[3])
            READ_POINT("named_point_5", self->namedPoints[4])
        }
        if (self->kind == ENEMY_HAPPY) {
            READ_INT("iGunkHits", self->gunkHits)
            READ_FLOAT("fRespawnTime", self->respawnTime)
            READ_BOOL("bHappyAttacks", self->teleportPoints)
            READ_STRING("sHappySpawner", self->happySpawner)
        }
        if (self->patrol) {
            READ_STRING("sPatrolPath", self->patrolPath)
            Path* path = FindPath(GetPathManager(), self->patrolPath, PathManager::kAllGroups);
            self->PathFollower_v11(path);
        }
        for (int i = 0; i < 5; i++) self->trails[i] = 0;
    } else {
        CEnemy__UpdateTarget(self);
        CSimple__RotateToYAngle(self, self->targetYaw, 0.0f, 0.0f);
        self->unk_864 = 1;
        self->activeLOD = 5;
    }
    if (self->kind == ENEMY_GRUNT) {
        self->attackRange = 1.0f;
        self->attackRangeSq = 1.0f;
    }
}

static inline int HasBlackBars(const CutscenePlayer* player)
{
    int bars = 1;
    if (player->bottomBar == 0) bars = 0;
    return bars;
}
static inline int CurrentLabel(const CActor* actor) { return actor->ts->threads[TS_THREAD_ANIM]->label; }

// Looks where the target is, the nearest avatar. During a cutscene the goal is a point far away.
void CEnemy__UpdateTarget(CEnemy* self)
{
    Vec3f from = self->CActor::pos;
    Vec3f d;
    self->target = NearestAvatar(from);
    self->goal = self->target->pos;
    if ((gGame->cutscenePlayer->flags & 0x800) || HasBlackBars(gGame->cutscenePlayer)) self->goal.Set(5000.0f, 0.0f, 0.0f);
    d = self->goal - from;
    self->targetDistSq = d.x * d.x + d.z * d.z;
    self->targetYaw = Atan2N(d.x, d.z);
    self->targetTurn = WrapPiN(self->angles.y - self->targetYaw);
    self->unk_924 = CurrentLabel(self->target);
}

// Starts the idle animation, for the grunt, the shaman and the stalker. Any variant but 0 does nothing.
void CEnemy__PlayIdleAnimation(CEnemy* self, int variant)
{
    if (variant) return;
    switch (self->kind) {
    case ENEMY_GRUNT:
    case ENEMY_SHAMAN:
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        break;
    case ENEMY_STALKER:
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        break;
    }
}

// Aims at a point. It does not turn by itself: the caller sets wantedYaw.
void CEnemy__TurnToward(CEnemy* self, const Vec3f& point)
{
    Vec3f& aim = self->aim;
    aim = point;
    self->aimYaw = Atan2N(aim.x - self->CActor::pos.x, aim.z - self->CActor::pos.z);
    self->aimTurn = WrapPiN(self->aimYaw - self->angles.y);
    self->aimDistSq = LenSq(point - self->CActor::pos);
}

// The point where others aim at it: a bone of the body, a little lower.
void CEnemy__GetAimPoint(CEnemy* self, Vec3f* out)
{
    Vec3f offset(0.0f, 0.0f, 0.0f);
    int bone = 0xFF;
    switch (self->kind) {
    case ENEMY_SHAMAN:
    case ENEMY_IMP:
    case ENEMY_HAPPY:
        bone = CActor__GetBoneMatrixAlt(self, "head");
        break;
    case ENEMY_WARRIOR:
    case ENEMY_STALKER:
    case ENEMY_ANGLER:
    case ENEMY_PUFFER:
    case ENEMY_SPAWNER:
    case ENEMY_OCTOPUS:
    case ENEMY_SPIDER:
    case ENEMY_SPIDER_ANG:
        bone = CActor__GetBoneMatrixAlt(self, "main");
        break;
    case ENEMY_GRUNT:
        bone = CActor__GetBoneMatrixAlt(self, "brow");
        break;
    }
    *out = CActor__GetBonePos(self, bone);
    switch (self->kind) {
    case ENEMY_WARRIOR: offset.Set(0.0f, -0.75f, 0.0f); break;
    case ENEMY_SHAMAN: offset.Set(0.0f, -0.25f, 0.0f); break;
    case ENEMY_STALKER: offset.Set(0.0f, -0.25f, 0.0f); break;
    case ENEMY_ANGLER: offset.Set(0.0f, -0.5f, 0.0f); break;
    case ENEMY_IMP: offset.Set(0.0f, -0.25f, 0.0f); break;
    case ENEMY_PUFFER: offset.Set(0.0f, -0.5f, 0.0f); break;
    case ENEMY_SPAWNER: offset.Set(0.0f, -0.5f, 0.0f); break;
    case ENEMY_OCTOPUS: offset.Set(0.0f, -0.25f, 0.0f); break;
    case ENEMY_SPIDER: offset.Set(0.0f, -0.75f, 0.0f); break;
    case ENEMY_SPIDER_ANG: offset.Set(0.0f, -0.5f, 0.0f); break;
    case ENEMY_GRUNT:
    case ENEMY_HAPPY: offset.Set(0.0f, -0.125f, 0.0f); break;
    }
    *out += offset;
}

// Adds the weapon to the inventory and takes it in the hand.
#define TAKE_WEAPON(type) CFighter__AddWeapon(self, type); CFighter__SelectWeapon(self, type)

// Gives the enemy the weapon of its kind. The two spiders have their shot too, but hold the claws.
void CEnemy__TakeWeapon(CEnemy* self)
{
    self->fireBone = 0xC;
    switch (self->kind) {
    case ENEMY_WARRIOR:
        self->fireBone = 0xC;
        TAKE_WEAPON(kWeaponClub);
        break;
    case ENEMY_OCTOPUS:
        self->fireBone = 0x11;
        TAKE_WEAPON(kWeaponOctopus);
        break;
    case ENEMY_SPIDER_ANG:
        CFighter__AddWeapon(self, kWeaponSpiderAnglerShot);
        TAKE_WEAPON(kWeaponClaws);
        break;
    case ENEMY_ANGLER:
        self->fireBone = 0;
        TAKE_WEAPON(kWeaponClaws);
        break;
    case ENEMY_SPIDER:
        CFighter__AddWeapon(self, kWeaponSpiderShot);
        TAKE_WEAPON(kWeaponClaws);
        break;
    case ENEMY_GRUNT:
    case ENEMY_STALKER:
    case ENEMY_IMP:
    case ENEMY_PUFFER:
        TAKE_WEAPON(kWeaponClaws);
        break;
    case ENEMY_HAPPY:
        self->fireBone = 0x17;
        if (self->teleportPoints) {     // bHappyAttacks
            TAKE_WEAPON(kWeaponHappyShot);
        } else {
            TAKE_WEAPON(kWeaponGunkShot);
        }
        break;
    case ENEMY_SHAMAN:
        TAKE_WEAPON(kWeaponShamanFire);
        break;
    case ENEMY_SPAWNER:
        self->fireBone = 0x11;
        TAKE_WEAPON(kWeaponSpawner);
        break;
    default:
        TAKE_WEAPON(kWeaponClaws);
        break;
    }
}

// Starts the trail behind the club of a warrior. unk_8E4 is its id.
void CEnemy__StartClubTrail(CEnemy* self)
{
    U8 bone = 0;
    if (self->unk_8E4) CEnemy__StopClubTrail(self);
    if (self->kind == ENEMY_WARRIOR) {
        if (!CActor__GetBoneMatrix(self, "club3", &bone)) bone = 0;
    }
    if (bone && self->kind == ENEMY_WARRIOR)
        self->unk_8E4 = Attacher__AttachEmitterToBone("WWMaceHeadTrail", (char*)self, CActor__GetBoneById(self, bone), 0.0f, 0.5f);
}

// Ends the trail behind the club.
void CEnemy__StopClubTrail(CEnemy* self)
{
    if (self->unk_8E4) Attacher__FreeById((void*)self->unk_8E4);
    self->unk_8E4 = 0;
}

// The attack begins: a ranged enemy shoots at its aim, the others arm their weapon.
void CEnemy__StartWeapon(CEnemy* self)
{
    if (self->ranged) {
        CEnemy__TakeWeapon(self);
        CFighter__FireWeapon(self, &self->aim, 0, 4.0f);
    } else {
        self->armed = 1;
        CFighter__EnableWeapon(self, 1);
    }
}

void CEnemy__StopWeapon(CEnemy* self)
{
    self->armed = 0;
    CFighter__EnableWeapon(self, 0);
}

// Gives the enemy a shield, if it has none.
void CEnemy__GiveShield(CEnemy* self)
{
    int shield = self->shield;
    if (shield) return;
    int bone = CActor__GetBoneMatrixAlt(self, "shield");
    SpawnEffect("TakAppear", &self->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, shield, shield);
    CActor__ShowBone((char*)self, bone, 1);
    self->shield = 1;
}

// Knocks the shield off: it flies up as a body of its own, whose time is set to never.
void CEnemy__DropShield(CEnemy* self)
{
    if (self->shield == 0) return;
    Vec3f vel, hand;
    hand = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "shield"));
    SetYZ(vel, 5.0f, -0.5f);
    vel.x = 1.0f;
    vel = vel * self->rot;
    CEnemy__SpawnBodyPart(self, "TikimenGrunt_Shield", &hand, &vel);
    PIECES(self)->time = 3.39e38f;
    SpawnEffect("rhino_hit", &self->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (self->shieldModel) Attacher__FreeById((void*)self->shieldModel);
    self->shield = 0;
}

int CEnemy__HasShield(CEnemy* self) { return self->shield; }

// The group with this id, or 0.
EnemyGroup* EnemyGroup__Find(int id)
{
    if (!gEnemyGroups.count) return 0;
    for (int i = 0; i < gEnemyGroups.count; i++) {
        EnemyGroup* group = gEnemyGroups[i];
        if (group->id == id) return group;
    }
    return 0;
}

// Takes the group out of the list of groups. It is not deleted.
void EnemyGroup__Unlist(CEnemy*, int id)
{
    if (!gEnemyGroups.count) return;
    for (int i = 0; i < gEnemyGroups.count; i++) {
        if (gEnemyGroups[i]->id == id) {
            gEnemyGroups.RemoveAt(i);
            return;
        }
    }
}

// Joins the group of its groupId, which is made when it does not exist. 0 is no group.
void CEnemy__JoinGroup(CEnemy* self)
{
    if (self->groupId == 0) return;
    self->group = EnemyGroup__Find(self->groupId);
    if (self->group == 0) {
        self->group = new EnemyGroup(self->groupId);
        gEnemyGroups.Add(self->group);
    }
    AddMember(self->group, self);
}

void CEnemy__SetGroup(CEnemy* self, int id)
{
    self->groupId = id;
    CEnemy__JoinGroup(self);
}

// Leaves its group. The last one deletes it.
void CEnemy__LeaveGroup(CEnemy* self)
{
    RemoveMember(self->group, self);
    if (!self->group->members.count) {
        EnemyGroup__Unlist(self, self->groupId);
        delete self->group;
    }
    self->group = 0;
}

// Number of enemies that are left in a group. The dead ones count while a shaman lives, who can bring them back.
int EnemyGroup__CountLeft(int id)
{
    EnemyGroup* group = EnemyGroup__Find(id);
    if (!group) return 0;
    int left = group->members.count;
    int shamans = CountKind(group, ENEMY_SHAMAN);
    if (shamans > 0) shamans -= CountInState(group, kEnemyStateDead, ENEMY_SHAMAN);
    if (!shamans) {
        left -= CountInState(group, kEnemyStateDead, -1);
        if (left < 0) left = 0;
    }
    return left;
}
}
