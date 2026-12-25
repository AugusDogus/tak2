// CExploder, the breakable object: what breaks it, how its pieces fly, what it leaves behind, and how it comes back.
#define OWNS_8008BC8C
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/missile.h"
#include "game/model.h"
#include "game/pickups.h"
#include "game/query.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"

// Sound of a breaking object, by the name of its pieces.
struct BreakSound {
    char basePiece[50];
    char sound[50];
    F32 volume;
};

// CExploder::specialAttackType, the ones that do not depend on the animation of the avatar.
enum {
    kSpecialAreaAttack = 5,     // an area attack of kind 0x2E
    kSpecialCatapultStone = 8
};

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern S32 lbl_8040706C;                // CProtagonist::pushHint: 1
extern GP(GroundShadowMgr) gShadows;
extern Vec3f lbl_803D613C;              // zero
extern BreakSound lbl_803A0280[7];

int SpawnEffect(const char* name, const Vec3f* pos, const Vec3f* up, int, int, float, float, int, float, float, int, int, int, int)
    asm("ParticleEffect__Spawn");
int PlaySoundAt(const char* name, const Vec3f* pos, int, int) asm("Sound__Play3D");
void ShakeCamera(float, float, float, float near, float far, CCameraMgr* camera, Vec3f pos) asm("CCameraMgr__ShakeFrom");
CSimple* CreateActor(const char* type, const char* model, const char*, const char*, const Vec3f& pos, int visibilitySet, float yaw)
    asm("Simple__CreateFromType");

void CExploder__BreakInPlace(CExploder* self);
void CExploder__Break(CExploder* self, const Vec3f& push);
void CExploder__BreakPinata(CExploder* self, const Vec3f& push);
void CExploder__BreakGunk(CExploder* self);
void CExploder__BreakToward(CExploder* self, const Vec3f& target, const Vec3f& impact);
void CExploder__SpawnContents(CExploder* self);
void CExploder__DropFeathers(CExploder* self, int count, const Vec3f& vel);
void CExploder__ScatterFeathers(CExploder* self, int count);
void CExploder__SpawnFloatersRR1(CExploder* self);
void CExploder__SpawnFloatersRR2(CExploder* self);
void CExploder__SpawnFloatersRR3(CExploder* self);
void CExploder__RemoveBroken(CExploder* self, float delay);
void CExploder__UpdateRespawn(CExploder* self);
int CExploder__IsRespawnBlocked(CExploder* self);
int CExploder__GetOwnSaveSize(CExploder* self);
}

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)
static inline bool HasLayer(const Flags& layers, const Flags& layer) { return (layers.v & layer.v) != 0; }
// Two tests of the type side by side would be merged into one range test.
static inline int HasType(const CSimple* actor, int type) { return actor->actorType == type; }
static inline void SendEvent(int id, CActor* data, CActor* sender, EventHandler* to)
{
    CEventDispatcher__Send((char*)&gEvents, id, (int)data, sender, to);
}

// Tells the AI script of the object how many hits are left.
static inline void SetScriptHits(CExploder* self)
{
    U8 flags = self->ts->threads[TS_THREAD_AI]->flags;
    self->ts->threads[TS_THREAD_AI]->flags |= TS_STARTED;
    ts_SetVarInt(self->ts, TS_THREAD_AI, "iHits", self->hitsLeft);
    self->ts->threads[TS_THREAD_AI]->flags = flags;
}

// Something touches the object: avatars, missiles, mounts, vehicles and movers break it if the settings say so.
void CExploder::Protagonist_v33(CActor* other, Contact* contact)
{
    if (landingBreaks) {
        if (LenSq(oldVel) > 4.0f) {
            CExploder__Break(this, vel);
            return;
        }
    }
    if (!IsType(other, kClass_Protagonist)) return;
    if (IsType(other, kClass_Missile)) {
        int weapon = ((CMissile*)other)->weapon->def->type;
        switch (weapon) {
        case -1:
            return;
        case 0x36:      // egg
            if (!exploderBreaks) return;
            CExploder__Break(this, lbl_803D613C);
            return;
        case 0x3B:      // catapult stone
            if (!specialAttacks) return;
            if (specialAttackType != kSpecialCatapultStone) return;
            CExploder__Break(this, lbl_803D613C);
            return;
        default: {
            if (!projectileBreaks) {
                if (!catapultStoneBreaks) return;
                if (weapon != 0x3D) return;     // the other catapult stone
            }
            Vec3f down;
            ZeroVec(down);
            SetY(down, -1.0f);
            hitsLeft--;
            if (hitsLeft <= 0) {
                if (pinata) CExploder__DropFeathers(this, 4, down);
                if (alchemyBush) {
                    if (hitsLeft == 0) CExploder__SpawnContents(this);
                } else
                    CExploder__Break(this, down);
            } else {
                if (pinata) CExploder__DropFeathers(this, 2, down);
                if (alchemyBush) CExploder__SpawnContents(this);
                if (strcasecmp(name, "spawn generator exp") == 0) CMover::HandleEvent(0x200A3, 0, this);
            }
            return;
        }
        }
    }
    if (IsType(other, kClass_Avatar)) {
        if (avatarBreaks != 1) return;
        if (subType >= EXPLODER_LOG_JAM_A && subType <= EXPLODER_RR3_BREAKABLE_B) {
            Vec3f push = other->vel;
            CExploder__Break(this, push);
            if (spawnFloaters != 1) return;
            if (subType == EXPLODER_LOG_JAM_A || subType == EXPLODER_LOG_JAM_B) CExploder__SpawnFloatersRR1(this);
            else if (subType == EXPLODER_RR2_BREAKABLE_A || subType == EXPLODER_RR2_BREAKABLE_B) CExploder__SpawnFloatersRR2(this);
            else if (subType == EXPLODER_RR3_BREAKABLE_A || subType == EXPLODER_RR3_BREAKABLE_B) CExploder__SpawnFloatersRR3(this);
        } else
            CExploder__BreakInPlace(this);
        return;
    }
    if (HasLayer(other->category, kLayer00000002)) {
        if (IsType(other, kClass_Catapult)) {
            if (!catapultBreaks) return;
            CCatapult* catapult = (CCatapult*)other;
            SendEvent(0x20036, 0, this, catapult);
            Vec3f push(0.0f, 0.0f, catapult->CRigidBody::state.vel.Length() * 1.5f);
            push = push * catapult->Rot();
            CExploder__Break(this, push);
        } else if (IsType(other, kClass_Mover)) {
            CMover* mount = (CMover*)other;
            if (mount->actorType != ACTOR_RHINO && mount->actorType != ACTOR_BOAR) return;
            if (!rhinoBreaks && !boarBreaks) return;
            SendEvent(0x20036, 0, this, mount);
            float speed = mount->moveSpeed;
            if (!(speed >= 3.0f)) {
                if (!boarBreaks) return;
            }
            Vec3f push(0.0f, 0.0f, speed * 1.5f);
            push = push * mount->Rot();
            CExploder__Break(this, push);
        }
    } else if (IsType(other, kClass_Mover)) {
        CMover* mover = (CMover*)other;
        if (riftBreaks) {
            if (mover->actorType != ACTOR_RIFT_KILL_FLOATER) return;
            CExploder__BreakToward(this, mover->CActor::pos, Unit(mover->rot.Fwd()));
        } else {
            if (mover->actorType != ACTOR_EXPLODINGDUMMY) return;
            SendEvent(0x20036, 0, this, mover);
        }
    }
}

static inline Vec3f From(const CActor* actor, const Vec3f& point) { return actor->pos - point; }

// Hit by a weapon. Only a melee weapon counts, or the special attack that the settings ask for.
int CExploder::Protagonist_v35(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b, char* xf, S32* result, int surface)
{
    Vec3f away;
    if (weapon->def && !weapon->def->GetKind()) {
        int special = 0;
        if (specialAttacks) {
            if (IsType(by, kClass_Avatar)) {
                int action = by->ts->threads[TS_THREAD_ANIM]->label;
                switch (specialAttackType) {
                case 0: if (((CAvatar*)by)->hitFlags & 8) special = 1; break;
                case 1: if (action == 0x5600 || action == 0x5601) special = 1; break;
                case 2: if (action == 0x4400 || action == 0x4401) special = 1; break;
                case 3: if (action == 0x3F00) special = 1; break;
                case 4: if (action == 0x3E04) special = 1; break;
                case 6: if (action == 0x3E05 || action == 0x3E06) special = 1; break;
                case 7: if (action == 0x6B00 || action == 0x6C00) special = 1; break;
                }
            }
        }
        if (specialAttacks && special && actorType == ACTOR_TARGET_DUMMY) {
            specialAttacks = 0;
            meleeBreaks = 1;
            SetScriptHits(this);
            CMover::Protagonist_v35(by, weapon, point, normal, a, b, xf, result, surface);
            return 1;
        }
        if (meleeBreaks || special) {
            if (specialAttacks) hitsLeft = 1;
            if (pinata) {
                if (chains && chains->first) {
                    ModelBoneChain* chain = chains->first;
                    Vec3f force = *normal;
                    force *= -250.0f;
                    for (int i = 1; i < chain->count; i++) chain->SetForce(i, force);
                }
                hitsLeft--;
                if (hitsLeft <= 0) {
                    if (pinata) CExploder__ScatterFeathers(this, 6);
                    away = From(this, by->pos);
                    away.Normalize();
                    away *= 1.5f;
                    CExploder__BreakPinata(this, away);
                } else {
                    if (pinata) CExploder__ScatterFeathers(this, 3);
                }
            } else if (alchemyBush) {
                if (hitsLeft > 0) CExploder__SpawnContents(this);
                hitsLeft--;
            } else {
                hitCount++;
                if (hitCount >= hitsToBreak) {
                    away = From(this, by->pos);
                    away.Normalize();
                    away *= 1.5f;
                    if (HasType(this, ACTOR_CIRCUITGUNK) || HasType(this, ACTOR_CIRCUITFUSEGUNK)) CExploder__BreakGunk(this);
                    else CExploder__Break(this, away);
                } else {
                    CMover::HandleEvent(0x200A3, 0, this);
                }
            }
        }
    }
    if (actorType != ACTOR_TARGET_DUMMY || !specialAttacks)
        CMover::Protagonist_v35(by, weapon, point, normal, a, b, xf, result, surface);
    return 1;
}

// Breaks it when breakDelay has run out, and with landingBreaks also when it is completely under water.
void CExploder::Actor_v14()
{
    if (breakPending) {
        float left = breakDelay - gTime.dt;
        breakDelay = left;
        if (!(left > 0.0f)) CExploder__Break(this, lbl_803D613C);
    }
    if (landingBreaks && percentSubmerged == 1.0f) CExploder__Break(this, lbl_803D613C);
    CMover::Actor_v14();
}

void CExploder::Protagonist_v25(F32 dt)
{
    CExploder__UpdateRespawn(this);
    CMover__BeginStep(this);      // CMover::Protagonist_v25, without its dt
}

static inline bool IsCarried(CSimple* actor)
{
    bool carried = true;
    if (!actor->carrier) carried = false;
    return carried;
}

// No collision while it is broken or carried.
int CExploder::Simple_v55()
{
    int bits = collisionParticipating;
    if (bits != -1) return bits;
    if (!envActive) return 0;
    if (!intact) return 0;
    if (IsCarried(this)) return 0;
    return 5;
}

// A target dummy is not broken by an area attack. From now on any melee hit counts, and its script is told.
static inline void HitDummy(CExploder* self)
{
    self->specialAttacks = 0;
    self->meleeBreaks = 1;
    SetScriptHits(self);
    EventHandler& handler = *self;
    SendEvent(0x2000F, self, self, &handler);
}

static inline Vec3f Size(const Aabb* box) { return box->hi - box->lo; }
static inline float ShortestSide(const Vec3f& size) { return MinN(size.x, MinN(size.y, size.z)); }

void CExploder::HandleEvent(int id, void* data, CActor* sender)
{
    if (id == 0xA014E) {
        respawn = 1;
        respawnLeft = 0.001f;
    }
    if (id == (EVENT_TO_ACTORS | EVENT_AREA_ATTACK)) {
        if (ts->flags & 1) return;
        if (specialAttacks) {
            AreaAttackEvent* attack = (AreaAttackEvent*)data;
            Vec3f away;
            away = CActor::pos - attack->pos;
            if (attack->kind == 0x32) {
                if (!(LenXZ(away) >= attack->range)) {
                    away.Normalize();
                    away *= 1.5f;
                    CExploder__Break(this, away);
                }
            } else if (specialAttackType == kSpecialAreaAttack) {
                if (attack->kind == 0x2E && !(LenXZ(away) >= attack->range)) {
                    if (actorType == ACTOR_TARGET_DUMMY) HitDummy(this);
                    else {
                        away.Normalize();
                        away *= 1.5f;
                        CExploder__Break(this, away);
                    }
                }
            } else if (specialAttackType == 3) {
                if (attack->kind == 0x2D && !(LenXZ(away) >= attack->range * 2.0f)) {
                    if (actorType == ACTOR_TARGET_DUMMY) HitDummy(this);
                    else {
                        away.Normalize();
                        away *= 1.5f;
                        CExploder__Break(this, away);
                    }
                }
            }
        }
    }
    if (id == 0x20031) {
        if (actorType == ACTOR_TRIGGERED_FADER) {
            CMover::HandleEvent(0x20031, data, sender);
            return;
        }
        breakPending = 1;
        breakDelay = 0.25f;
        return;
    }
    if (id == (EVENT_TO_ACTORS | EVENT_GO)) {
        if (actorType == ACTOR_TRIGGERED_FADER) {
            CMover::HandleEvent(EVENT_TO_ACTORS | EVENT_GO, data, sender);
            return;
        }
        breakPending = 1;
        breakDelay = 0.0f;
        return;
    }
    if (id == 0x20142) {
        CActor* target = (CActor*)data;
        CExploder__BreakToward(this, target->pos, Unit(target->rot.Fwd()));
        return;
    }
    if (id == (EVENT_TO_ACTORS | EVENT_FIND_TARGET)) {
        if (ts->flags & 1) return;
        FindTargetEvent* find = (FindTargetEvent*)data;
        if (FindTargetEvent__TestActor(find, this)) find->found = this;
        return;
    }
    if (!intact) {
        CMover::HandleEvent(id, data, sender);
        return;
    }
    if (id == (EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_TO_LEVEL | EVENT_BLAST)) {
        BlastEvent* blast = (BlastEvent*)data;
        if (!exploderBreaks) return;
        if (breakPending) return;
        int breaks = 1;
        if (!takGrenadeBreaks && blast->kind == 2) breaks = blast->owner != 0x2A && blast->owner != 0x2B;
        if (!breaks) return;
        Vec3f size = Size(ts->GetBox(0.0f));
        float reach = ShortestSide(size);
        Vec3f d = blast->pos - CActor::pos;
        float distanceSq = LenSq(d);
        float radius = blast->innerRadius;
        if (actorType == ACTOR_EXPLODINGBARREL) radius = blast->radius;
        float range = reach + radius;
        if (!(distanceSq >= range * range)) {
            breakPending = 1;
            breakDelay = RANDOM(0.2f, 0.3f);
        }
        return;
    }
    CMover::HandleEvent(id, data, sender);
}

static inline void PlayBreakEffect(CExploder* self, const Vec3f& at, const Vec3f* up)
{
    SpawnEffect(self->baseEmitter, &at, up, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}

// The sound from the settings, or the one that belongs to the pieces.
static inline void PlayBreakSound(CExploder* self)
{
    if (strcmp(self->soundName, "") == 0) {
        for (unsigned i = 0; i <= 6; i++) {
            if (strcasecmp(lbl_803A0280[i].basePiece, self->basePiece) == 0) {
                Sfx__Play3D(lbl_803A0280[i].sound, self, lbl_803A0280[i].volume, 0.0f, 0);
                break;
            }
        }
    } else {
        PlaySoundAt(self->soundName, &self->CActor::pos, 0, 0);
    }
}

static inline void RemoveBroken(CExploder* self)
{
    CExploder__RemoveBroken(self, 0.0f);
    self->intact = 0;
    self->breakPending = 0;
}

static inline void SendBroken(CExploder* self)
{
    CSimple__UpdateCollisionMask(self);
    EventHandler& handler = *self;
    SendEvent(EVENT_TO_ACTORS | EVENT_BROKEN, self, self, &handler);
}

static inline void SetMass(CRigidBody* body, float mass, float invMass)
{
    body->mass = mass;
    body->invMass = invMass;
}

extern "C" {
// Breaks the object into pieces that fall straight down.
void CExploder__BreakInPlace(CExploder* self)
{
    Vec3f at;
    Vec3f zero(0.0f, 0.0f, 0.0f);
    for (BreakPiece* piece = self->pieces; piece; piece = piece->next) {
        piece->offset = piece->offset * self->rot;
        ModelRef model;
        Database__GetReferenceStorage((Instance*)piece->model, &model);
        piece->debris = new CShatterPieces(&model, self->CActor::pos + piece->offset, self->rot, zero, zero, self->pieceLifeTime,
                                           self->piecesCollide, self->piecesApplyLighting, 2.0f);
        Cast__AddNonProtagonist((char*)gActorMgr, piece->debris);
    }
    if (self->baseEmitter[0]) {
        Vec3f up;
        ZeroVec(up);
        SetY(up, 1.0f);
        at = self->CActor::pos;
        AddY(at, 1.0f);
        PlayBreakEffect(self, at, &up);
    }
    PlayBreakSound(self);
    RemoveBroken(self);
    SendBroken(self);
}

// Breaks the object. The pieces fly up and to the sides in the river levels, down at the natural bridge and outwards
// everywhere else; push is added to their velocity.
void CExploder__Break(CExploder* self, const Vec3f& push)
{
    Vec3f at;
    for (BreakPiece* piece = self->pieces; piece; piece = piece->next) {
        Vec3f vel;
        Vec3f spin;
        if (self->subType >= EXPLODER_LOG_JAM_A && self->subType <= EXPLODER_RR3_BREAKABLE_B) {
            piece->offset = piece->offset * self->rot;
            vel = piece->offset;
            vel.Normalize();
            spin = vel;
            vel += push;
            { float x = vel.x; x *= RANDOM(-1.5f, 1.5f); vel.x = x; }
            { float z = vel.z; z *= RANDOM(-1.5f, 1.5f); vel.z = z; }
            SetY(vel, 6.0f);
        } else if (self->subType == EXPLODER_NATURAL_BRIDGE) {
            piece->offset = piece->offset * self->rot;
            vel = piece->offset;
            vel.Normalize();
            spin = vel;
            vel += push;
            { float x = vel.x; x *= RANDOM(-1.5f, 1.5f); vel.x = x; }
            { float z = vel.z; z *= RANDOM(-1.5f, 1.5f); vel.z = z; }
            SetY(vel, -6.0f);
        } else {
            piece->offset = piece->offset * self->rot;
            vel = piece->offset;
            vel.Normalize();
            spin = vel * 4.0f;
            vel *= 4.0f;
            vel.y += 5.0f;
            vel += push;
        }
        ModelRef model;
        Database__GetReferenceStorage((Instance*)piece->model, &model);
        piece->debris = new CShatterPieces(&model, self->CActor::pos + piece->offset, self->rot, vel, spin, self->pieceLifeTime,
                                           self->piecesCollide, self->piecesApplyLighting, 2.0f);
        Cast__AddNonProtagonist((char*)gActorMgr, piece->debris);
        if (self->pieceEmitter[0]) CShatterPieces__AttachEmitter(piece->debris, self->pieceEmitter);
        if (self->baseEmitter[0] && self->useAsPieceEffect) {
            Vec3f up;
            ZeroVec(up);
            SetY(up, 1.0f);
            at = self->CActor::pos + piece->offset;
            PlayBreakEffect(self, at, &up);
        }
    }
    if (self->baseEmitter[0] && !self->useAsPieceEffect) {
        Vec3f up;
        ZeroVec(up);
        SetY(up, 1.0f);
        at = self->CActor::pos;
        AddY(at, 1.0f);
        PlayBreakEffect(self, at, &up);
    }
    PlayBreakSound(self);
    if (self->spawn) CExploder__SpawnContents(self);
    RemoveBroken(self);
    if (self->splashDamage) {
        BlastEvent blast;
        blast.kind = 4;
        blast.pos = self->CActor::pos;
        blast.innerRadius = self->splashRadius * 0.5f;
        blast.radius = self->splashRadius;
        blast.power = self->splashDamageAmount;
        blast.knockUp = 1;
        CEventDispatcher__SendToAll(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_TO_LEVEL | EVENT_BLAST, &blast, self);
        ShakeCamera(0.5f, 0.25f, 20.0f, 5.0f, 15.0f, gCameraMgr, self->CActor::pos);
    }
    SendBroken(self);
}

// Breaks a pinata: the pieces fly outwards faster and fade sooner.
void CExploder__BreakPinata(CExploder* self, const Vec3f& push)
{
    Vec3f at;
    for (BreakPiece* piece = self->pieces; piece; piece = piece->next) {
        Vec3f vel;
        Vec3f spin;
        piece->offset = piece->offset * self->rot;
        vel = piece->offset;
        vel.Normalize();
        spin = vel * 6.0f;
        vel *= 6.0f;
        vel.y += 1.0f;
        vel += push;
        ModelRef model;
        Database__GetReferenceStorage((Instance*)piece->model, &model);
        piece->debris = new CShatterPieces(&model, self->CActor::pos + piece->offset, self->rot, vel, spin, self->pieceLifeTime,
                                           self->piecesCollide, self->piecesApplyLighting, 0.5f);
        Cast__AddNonProtagonist((char*)gActorMgr, piece->debris);
        if (self->pieceEmitter[0]) CShatterPieces__AttachEmitter(piece->debris, self->pieceEmitter);
    }
    if (self->baseEmitter[0]) {
        Vec3f up;
        ZeroVec(up);
        SetY(up, 1.0f);
        at = self->CActor::pos;
        AddY(at, 1.0f);
        PlayBreakEffect(self, at, &up);
    }
    PlayBreakSound(self);
    if (self->spawn) CExploder__SpawnContents(self);
    RemoveBroken(self);
    if (self->splashDamage) {
        BlastEvent blast;
        blast.kind = 4;
        blast.pos = self->CActor::pos;
        blast.innerRadius = self->splashRadius * 0.5f;
        blast.radius = self->splashRadius;
        blast.power = self->splashDamageAmount;
        blast.knockUp = 1;
        CEventDispatcher__SendToAll(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_TO_LEVEL | EVENT_BLAST, &blast, self);
        ShakeCamera(0.5f, 0.25f, 20.0f, 5.0f, 15.0f, gCameraMgr, self->CActor::pos);
    }
    SendBroken(self);
}

// Breaks the gunk of a circuit: the pieces drop and spin.
void CExploder__BreakGunk(CExploder* self)
{
    Vec3f at;
    Vec3f vel;
    Vec3f spin;
    for (BreakPiece* piece = self->pieces; piece; piece = piece->next) {
        piece->offset = piece->offset * self->rot;
        vel = piece->offset;
        vel.Normalize();
        spin = vel * 4.0f;
        vel.x = 0.0f;
        vel.z = 0.0f;
        vel.y = -1.0f;
        ModelRef model;
        Database__GetReferenceStorage((Instance*)piece->model, &model);
        piece->debris = new CShatterPieces(&model, self->CActor::pos + piece->offset, self->rot, vel, spin, self->pieceLifeTime,
                                           self->piecesCollide, self->piecesApplyLighting, 2.0f);
        Cast__AddNonProtagonist((char*)gActorMgr, piece->debris);
        if (self->pieceEmitter[0]) CShatterPieces__AttachEmitter(piece->debris, self->pieceEmitter);
    }
    if (self->baseEmitter[0]) {
        at = self->CActor::pos;
        SpawnEffect(self->baseEmitter, &at, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    PlayBreakSound(self);
    RemoveBroken(self);
    SendBroken(self);
}

// Breaks the object into light pieces without collision that fly to target and turn across the direction of the impact.
// Sets the gravity of the physics to 10 against that direction, and to -0.1 in y.
void CExploder__BreakToward(CExploder* self, const Vec3f& target, const Vec3f& impact)
{
    Vec3f at;
    Vec3f gravity;
    Vec3f up;
    Vec3f side;
    gravity = -impact * 10.0f;
    SetY(gravity, -0.1f);
    up.Set(0.0f, 1.0f, 0.0f);
    side = -Cross(impact, up);
    BreakPiece__FindAll(self->basePiece, &self->pieces);
    for (BreakPiece* piece = self->pieces; piece; piece = piece->next) {
        Vec3f vel;
        Vec3f spin;
        piece->offset = piece->offset * self->rot;
        vel = target - self->Pos();
        vel.Normalize();
        vel *= RANDOM(1.5f, 2.5f);
        { float y = vel.y; vel.y = y * RANDOM(1.0f, 2.0f); }
        spin = side * RANDOM(2.0f, 5.5f);
        ModelRef model;
        Database__GetReferenceStorage((Instance*)piece->model, &model);
        piece->debris = new CShatterPieces(&model, self->CActor::pos + piece->offset, self->rot, vel, spin, self->pieceLifeTime,
                                           0, self->piecesApplyLighting, 2.0f);
        vel = target - piece->offset;
        vel.Normalize();
        Physics__SetGravity(gravity);
        SetMass(piece->debris, 0.001f, 1.0f / 0.001f);
        piece->debris->pushHint = lbl_8040706C;
        Cast__AddNonProtagonist((char*)gActorMgr, piece->debris);
        if (self->pieceEmitter[0]) CShatterPieces__AttachEmitter(piece->debris, self->pieceEmitter);
    }
    if (self->baseEmitter[0]) {
        Vec3f up;
        ZeroVec(up);
        SetY(up, 1.0f);
        at = self->CActor::pos;
        AddY(at, 1.0f);
        PlayBreakEffect(self, at, &up);
    }
    PlayBreakSound(self);
    if (self->spawn) CExploder__SpawnContents(self);
    RemoveBroken(self);
    CSimple__UpdateCollisionMask(self);
}
}

// to = from + a random number
#define JITTER(to, from, lo, hi) { float v = from; v += Random__FloatRange(lo, hi); to = v; }

extern "C" {
// Spawns what the setting spawn_type names: 0x55 "feather", 0x57 "bluefeather" and "maxfeather", 0x5E "ALCMY_Animal",
// 0x5F "ALCMY_Mineral", 0x65 "ALCMY_Vegetable", 0x67 "dreammana".
void CExploder__SpawnContents(CExploder* self)
{
    CPickup* pickup;
    switch (self->spawnType) {
    case 0x55: {
        Vec3f vel;
        ZeroVec(vel);
        SetY(vel, 4.0f);
        Pickup__SpawnFeather(self->CActor::pos, vel, self->visibilitySet, -1, 10.0f);
        break;
    }
    case 0x57: {
        Vec3f vel;
        ZeroVec(vel);
        SetY(vel, 8.0f);
        pickup = new CPickup(PICKUP_BLUE_FEATHER, self->CActor::pos, self->visibilitySet);
        pickup->vel = vel;
        break;
    }
    case 0x67: {
        Vec3f vel;
        ZeroVec(vel);
        SetY(vel, 8.0f);
        pickup = new CPickup(PICKUP_DREAM_MANA, self->CActor::pos, self->visibilitySet);
        pickup->vel = vel;
        break;
    }
    case 0x5E: {
        Vec3f vel;
        const Vec3f& pos = self->CActor::pos;
        Vec3f at = pos;
        ZeroVec(vel);
        SetY(vel, 3.0f);
        at.y = pos.y + 0.1f;
        for (int i = 0; i < 4; i++) {
            JITTER(at.x, at.x, -0.5f, 0.5f)
            JITTER(at.z, at.z, -0.5f, 0.5f)
            float yaw = Random__FloatRange(-3.0f, 3.0f);
            CSimple* animal = CreateActor("ALCMY_Animal", "ALCMY_Animal", "", "", at, self->visibilitySet, yaw);
            if (!animal) return;
            Vec3f scale;
            scale.x = Random__FloatRange(0.75f, 1.25f);
            scale.y = Random__FloatRange(0.75f, 1.25f);
            scale.z = Random__FloatRange(0.75f, 1.25f);
            CSimple__ScaleToTarget(animal, &scale, 0.01f, 0.0f, 0);
            CSimple__HideShadow(animal, 1);
            CSimple__SetBoxSizeY(animal, 0.5f);
        }
        break;
    }
    case 0x5F: {
        Vec3f vel;
        Vec3f at = self->CActor::pos;
        ZeroVec(vel);
        SetY(vel, 3.0f);
        for (int i = 0; i < 5; i++) {
            pickup = new CPickup(PICKUP_ALCHEMY_MINERAL, at, self->visibilitySet);
            if (!pickup) return;
            pickup->vel = vel;
            CSimple__HideShadow(pickup, 1);
            CSimple__SetBoxSizeX(pickup, 0.5f);
            CSimple__SetBoxSizeY(pickup, 0.5f);
            CSimple__SetBoxSizeZ(pickup, 0.5f);
            CMover__SetStepUpHeight(pickup, 0.1f);
            switch (i) {
            case 0:
                JITTER(at.x, self->Pos().x, 0.1f, 0.75f)
                JITTER(Self(vel).y, Self(vel).y, 0.0f, 1.5f)
                break;
            case 1:
                JITTER(at.x, self->Pos().x, -0.75f, 0.1f)
                JITTER(Self(vel).y, Self(vel).y, 0.0f, 1.5f)
                break;
            case 2:
                at.x = self->Pos().x;
                JITTER(at.z, self->Pos().z, -0.75f, 0.1f)
                JITTER(Self(vel).y, Self(vel).y, 0.0f, 1.5f)
                break;
            case 3:
                JITTER(at.z, self->Pos().z, 0.1f, 0.75f)
                JITTER(Self(vel).y, Self(vel).y, 0.0f, 1.5f)
                break;
            }
        }
        break;
    }
    case 0x65: {
        Vec3f vel;
        ZeroVec(vel);
        SetY(vel, 3.0f);
        vel.x = Random__FloatRange(-3.0f, 3.0f);
        Self(vel).z = Random__FloatRange(-3.0f, 3.0f);
        Vec3f at = self->CActor::pos;
        at.y += 1.0f;
        pickup = new CPickup(PICKUP_ALCHEMY_VEGETABLE, at, self->visibilitySet);
        if (!pickup) return;
        pickup->vel = vel;
        CPickup__SetStationary(pickup, 0);
        CSimple__SetBoxSizeY(pickup, 0.5f);
        CMover__SetStepUpHeight(pickup, 0.1f);
        break;
    }
    }
}
}

// A coordinate moved by 0.5 to 1.5 to the side given by sign. Two forms: x goes by reference, z by value.
static inline float ScatterX(const F32& x, float sign) { float v = x; return v + RANDOM(0.5f, 1.5f) * sign; }
static inline float ScatterZ(float z, float sign) { return z + RANDOM(0.5f, 1.5f) * sign; }

// NormFast with the squares in a named vector, which the code needs here.
static inline float SquaredLength(const Vec3f& v)
{
    Vec3f squares = v * v;
    return squares.Ref().x + squares.Ref().y + squares.Ref().z;
}
static inline void ScaleToUnit(Vec3f& v)
{
    float length = sqrtf(SquaredLength(v));
    v *= 1.0f / length;
}

// Velocity of a node, from its last step if there was one.
static inline Vec3f NodeVel(const DynamicBoneChain* chain, int i)
{
    if (IsZero(chain->dt, 1.0f)) return chain->nodes[i].vel;
    float inv = 1.0f / chain->dt;
    return (chain->links[i].pos - chain->nodes[i].pos).Ref() * inv;
}

extern "C" {
// Drops feathers with the velocity vel from the end of the bone chain, or beside the object if it has none. The sign starts
// at 0, so they are never moved to the positive side.
void CExploder__DropFeathers(CExploder* self, int count, const Vec3f& vel)
{
    for (int i = 0; i < count; i++) {
        Vec3f at;
        if (self->chains) {
            at = self->chains->first->Pos(self->chains->first->count - 1);
        } else {
            float sign = 0.0f;
            if (!(RANDOM(0.0f, 1.0f) >= 0.5f)) sign = -1.0f;
            float x = ScatterX(self->CActor::pos.x, sign);
            Self(at).x = x;
            if (!(RANDOM(0.0f, 1.0f) >= 0.5f)) sign = -1.0f;
            Self(at).z = ScatterZ(self->Pos().z, sign);
            Self(at).y = self->Pos().y - 1.0f;
        }
        Pickup__SpawnFeather(at, vel, self->visibilitySet, -1, 10.0f);
    }
}

// The same with a random velocity for each. From a chain they fly off its end, turned by 2 to 4 radians.
void CExploder__ScatterFeathers(CExploder* self, int count)
{
    for (int i = 0; i < count; i++) {
        Vec3f vel;
        Vec3f at;
        float sign = 1.0f;
        Mat33 rot;
        rot.SetIdentity();
        if (self->chains) {
            ModelBoneChain* chain = self->chains->first;
            vel = NodeVel(chain, chain->count - 1);
            at = chain->Pos(chain->count - 1);
            vel = at - self->CActor::pos;
            ScaleToUnit(vel);
            float yaw = Atan2(vel.x, Self(vel).z);
            yaw += RANDOM(2.0f, 4.0f);
            rot.SetRotY(yaw);
            vel = vel * rot;
            vel *= RANDOM(2.0f, 3.0f);
        } else {
            float x = RANDOM(-4.0f, 4.0f);
            float y = RANDOM(1.0f, 5.0f);
            float z = RANDOM(-4.0f, 4.0f);
            Self(vel).Set(x, y, z);
            if (!(RANDOM(0.0f, 1.0f) >= 0.5f)) sign = -1.0f;
            at.x = ScatterX(self->CActor::pos.x, sign);
            if (!(RANDOM(0.0f, 1.0f) >= 0.5f)) sign = -1.0f;
            at.z = ScatterZ(self->Pos().z, sign);
            at.y = self->Pos().y - 1.0f;
        }
        Pickup__SpawnFeather(at, vel, self->visibilitySet, -1, 10.0f);
    }
}
}

// Creates a floater, or returns from the function.
#define SPAWN_MODEL(model, pos, yaw)                                                                                     \
    {                                                                                                                    \
        floater = CreateActor("River Floater", model, "", "", pos, -1, yaw);                                             \
        if (!floater) return;                                                                                            \
        CRiverFloater__SetLifeTime((CRiverFloater*)floater, self->riverFloaterLifespan);                                                                \
        CRiverFloater__SetRiverId((CRiverFloater*)floater, self->riverFloatersCollide);                                                                        \
    }

// Spawns the floater that riverFloaters[slot] asks for. The six models of a river have the numbers from `first` on.
#define SPAWN_FLOATER(slot, river, first, pos, yaw)                                                                      \
    if (self->riverFloaters[slot] == first) {                                                                            \
        SPAWN_MODEL(river "_FloaterA", pos, yaw)                                                                         \
    } else if (self->riverFloaters[slot] == first + 1) {                                                                 \
        SPAWN_MODEL(river "_FloaterADark", pos, yaw)                                                                     \
    } else if (self->riverFloaters[slot] == first + 2) {                                                                 \
        SPAWN_MODEL(river "_FloaterB", pos, yaw)                                                                         \
    } else if (self->riverFloaters[slot] == first + 3) {                                                                 \
        SPAWN_MODEL(river "_FloaterBDark", pos, yaw)                                                                     \
    } else if (self->riverFloaters[slot] == first + 4) {                                                                 \
        SPAWN_MODEL(river "_FloaterC", pos, yaw)                                                                         \
    } else if (self->riverFloaters[slot] == first + 5) {                                                                 \
        SPAWN_MODEL(river "_FloaterCDark", pos, yaw)                                                                     \
    }
#define BESIDE(sign, d) Vec3f(self->Pos().x sign d, self->Pos().y, self->Pos().z sign d)

static inline void SetCollisionLayers(CSimple* actor, Flags layers)
{
    actor->collisionLayers = layers.Only(kLayer1FBFFFFF.Plus(kLayer00400000));
    CSimple__UpdateCollisionMask(actor);
}

extern "C" {
// River Run 1: up to five floaters in a diagonal row through the object. The first one that fails ends it.
void CExploder__SpawnFloatersRR1(CExploder* self)
{
    CSimple* floater;
    SPAWN_FLOATER(0, "RR1", 1, self->CActor::pos, 0.0f)
    SPAWN_FLOATER(1, "RR1", 1, BESIDE(-, 1.25f), 2.0f)
    SPAWN_FLOATER(2, "RR1", 1, BESIDE(+, 1.25f), 3.0f)
    SPAWN_FLOATER(3, "RR1", 1, BESIDE(-, 2.5f), 4.0f)
    SPAWN_FLOATER(4, "RR1", 1, BESIDE(+, 2.5f), 5.0f)
}

// River Run 2.
void CExploder__SpawnFloatersRR2(CExploder* self)
{
    CSimple* floater;
    SPAWN_FLOATER(0, "RR2", 7, self->CActor::pos, 0.0f)
    SPAWN_FLOATER(1, "RR2", 7, BESIDE(-, 1.25f), 2.0f)
    SPAWN_FLOATER(2, "RR2", 7, BESIDE(+, 1.25f), 3.0f)
    SPAWN_FLOATER(3, "RR2", 7, BESIDE(-, 2.5f), 4.0f)
    SPAWN_FLOATER(4, "RR2", 7, BESIDE(+, 2.5f), 5.0f)
}

// River Run 3.
void CExploder__SpawnFloatersRR3(CExploder* self)
{
    CSimple* floater;
    SPAWN_FLOATER(0, "RR3", 13, self->CActor::pos, 0.0f)
    SPAWN_FLOATER(1, "RR3", 13, BESIDE(-, 1.25f), 2.0f)
    SPAWN_FLOATER(2, "RR3", 13, BESIDE(+, 1.25f), 3.0f)
    SPAWN_FLOATER(3, "RR3", 13, BESIDE(-, 2.5f), 4.0f)
    SPAWN_FLOATER(4, "RR3", 13, BESIDE(+, 2.5f), 5.0f)
}

// Takes the broken object away after a delay. One that respawns, the gunk, the cages and everything in Catapult Chaos are
// only hidden. The first avatar stops standing on it or hanging from it.
void CExploder__RemoveBroken(CExploder* self, float delay)
{
    if (self->actorType == ACTOR_CIRCUITGUNK || HasType(self, ACTOR_CIRCUITFUSEGUNK) || self->actorType == ACTOR_CAGE) {
        self->Actor_v11(1);
        CProtagonist__DisableCollision(self);
    } else if (self->respawn || gWorld->setup->level == LEVEL_D_PULT) {
        self->Actor_v11(1);
        CProtagonist__DisableCollision(self);
        Render__FadeShadow(gShadows, (GroundShadow*)self->shadow, 0.0f, 0.01f);
        self->respawnPending = 0;
        self->respawnLeft = self->respawnTime;
    } else {
        CActor__MarkForDeath(self, delay);
    }
    GP(AvatarMode)* modes = gWorld->GetPlayer(0)->modes;
    if (((AvatarModeRoam*)modes[AVATAR_MODE_ROAM])->ground == self) {
        AvatarModeRoam__SetGround((AvatarModeRoam*)modes[AVATAR_MODE_ROAM], 0);
        CProtagonist__DisableCollision(self);
    }
    if (((AvatarModeLedge*)modes[AVATAR_MODE_LEDGE])->hang.base == self)
        AvatarLedgeState__LetGo(&((AvatarModeLedge*)modes[AVATAR_MODE_LEDGE])->hang);
}

// Counts down to the respawn. The object then waits until nothing is near, and grows from nothing in 1.5 seconds.
void CExploder__UpdateRespawn(CExploder* self)
{
    if (!self->respawn) return;
    if (self->respawnLeft > 0.0f) {
        Approach(self->respawnLeft, 0.0f, gTime.dt);
        if (self->respawnLeft == 0.0f) self->respawnPending = 1;
    }
    if (self->respawnPending && !self->spawnedActor && !CExploder__IsRespawnBlocked(self)) {
        self->respawnPending = 0;
        self->intact = 1;
        self->breakPending = 0;
        self->Actor_v11(0);
        CProtagonist__EnableCollision(self);
        CSimple__UpdateCollisionMask(self);
        Vec3f scale;
        scale.Set(0.001f, 0.001f, 0.001f);
        CSimple__SetScale(self, &scale);
        scale.Set(1.0f, 1.0f, 1.0f);
        CSimple__ScaleToTarget(self, &scale, 1.5f, 0.0f, 0);
        Render__FadeShadow(gShadows, (GroundShadow*)self->shadow, 1.0f, 2.5f);
        SpawnEffect(self->respawnPartfx, &self->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        PlaySoundAt(self->respawnSoundName, &self->CActor::pos, 0, 0);
    }
}

// Makes it move and collide like any other mover (setting MovesInWorld).
void CExploder__SetMovesInWorld(CExploder* self)
{
    self->pushHint = 0;
    self->category |= kLayer01000000;
    SetCollisionLayers(self, kLayer10000000);
    CFloater__SetStationary(self, 0);
}

// Is a mover, an avatar or a missile within 2 units?
int CExploder__IsRespawnBlocked(CExploder* self)
{
    CQuerySphere query;
    SphereShape& sphere = query.sphere;
    sphere.Set(self->CActor::pos, 2.0f);
    query.includeMask = kLayer01000000;
    int found = CastQuery(&query) != 0;
    return found;
}
}

// CExploder::GetTypeName. As a member it would emit the vtables here.
extern "C" const char* CExploder__GetTypeName(CExploder* self) { return "Exploder"; }

extern "C" int CExploder__GetOwnSaveSize(CExploder* self) { return 16; }

int CExploder::Actor_v22() { return CExploder__GetOwnSaveSize(this) + CMover::Actor_v22(); }

int CExploder::Actor_v23(void* record, int save)
{
    CMover::Actor_v23((char*)record + CExploder__GetOwnSaveSize(this), save);
    return CExploder::Actor_v22();
}
