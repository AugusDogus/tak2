// What comes off an enemy: the pickups it leaves, the glow of its eyes and joints, its body parts and the helpers that ride
// on it. Also its blow on the ground.
#define OWNS_800CDEB0
#include "game/functions.h"
#include "game/array.h"
#include "game/actor_mgr.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/pickups.h"
#include "game/script.h"
#include "math/color.h"
#include "math/geom.h"
#include "math/mtx.h"

// A body part in the list CEnemy::pieces. The parts gather again when a tikimen comes back to life (state 6).
struct BodyPart {
    GP(CShatterPieces) body;
    GP(BodyPart) next;
    F32 endTime;                        // 0x08, from then on it is drawn to the enemy at full speed
};

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern S32 lbl_803D6A94[];              // number of the current frame
extern U8 lbl_804050C4;                 // bone "brow" of the grunt
extern Color lbl_804050CC;              // eye glow, off
extern Color lbl_804050D0;              // eye glow, on

// Static local of CEnemy__UpdateEyeGlow with its guard.
extern Vec3f eyes[2] asm("lbl_803BF77C");
extern S32 eyesAreSet asm("lbl_80405BA4");

int SetParticleColor(U32 id, Color color) asm("Particle__SetOwnedColor");
int SetParticlePos(U32 id, const Vec3f& pos) asm("Particle__SetOwnedWorldPosition");
int SetParticleDir(U32 id, const Vec3f& dir) asm("Particle__SetOwnedDirection");
void ShakeCamera(float, float, float, float near, float far, CCameraMgr* camera, Vec3f pos) asm("CCameraMgr__ShakeFrom");

void CEnemy__SpawnBodyPart(CEnemy* self, const char* model, const Vec3f* pos, const Vec3f* vel);
}

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)

// Moves y halfway down to the height h.
static inline void LowerHalfway(Vec3f& v, float h) { if (h < v.y) v.y = v.y - (v.y - h) * 0.5f; }
static inline void SetVel(CActor* actor, const Vec3f& vel) { actor->vel = vel; }

extern "C" {
// Leaves a pickup where the enemy is: a spawn feather for the tikimen, dream mana for the nightmares.
void CEnemy__DropPickup(CEnemy* self)
{
    Vec3f pos = self->CActor::pos;
    int kind;
    switch (self->kind) {
    case ENEMY_GRUNT:
    case ENEMY_WARRIOR:
    case ENEMY_SHAMAN:
        kind = PICKUP_SPAWN_FEATHER;
        break;
    case ENEMY_IMP:
        kind = PICKUP_DREAM_MANA;
        LowerHalfway(pos, self->goal.y);
        break;
    default:
        kind = PICKUP_DREAM_MANA;
        break;
    }
    CPickup* pickup = Pickup__CreateByKind(kind, pos, self->visibilitySet);
    if (pickup) {
        pickup->magnetDelay = 1.25f;
        CPickup__SetDeathTimer(pickup, RANDOM(6.0f, 10.0f));
        pickup->excludeMask = kLayer00000001;
    }
}

// Throws count small pickups from pos. They fly away from the target, to the side that fits the blow it strikes
// (CEnemy::targetAnim is the animation of the target).
void CEnemy__ThrowMiniPickups(CEnemy* self, int count, Vec3f* pos, Vec3f*)
{
    Vec3f away;
    Mtx33 frame;
    away = self->Pos() - self->goal;
    Matrix3__FromDirection(&frame, &away, 2, 1, 1);
    int kind = PICKUP_MINI_DREAM_MANA;
    switch (self->kind) {
    case ENEMY_GRUNT:
    case ENEMY_WARRIOR:
    case ENEMY_SHAMAN:
        kind = PICKUP_MINI_SPAWN_FEATHER;
        break;
    }
    for (int i = 0; i < count; i++) {
        Vec3f vel;
        ZeroVec(vel);
        switch (self->targetAnim) {
        case 0x3E01:
            vel.x = RANDOM(2.5f, 1.5f);
            vel.z = RANDOM(1.5f, 0.5f);
            SetY(vel, 4.0f);
            break;
        case 0x3E02:
            vel.x = RANDOM(-2.5f, -1.5f);
            vel.z = RANDOM(1.5f, 0.5f);
            SetY(vel, 4.0f);
            break;
        case 0x3E04:
            vel.x = RANDOM(-0.75f, 0.75f);
            vel.z = RANDOM(3.5f, 2.0f);
            SetY(vel, 7.0f);
            break;
        default:
            vel.x = RANDOM(-0.75f, 0.75f);
            vel.z = RANDOM(3.5f, 2.0f);
            SetY(vel, 3.0f);
            break;
        }
        vel = vel * frame;
        CPickup* pickup = Pickup__CreateByKind(kind, *pos, self->visibilitySet);
        if (pickup) {
            SetVel(pickup, vel);
            pickup->magnetDelay = 1.0f;
            CPickup__SetDeathTimer(pickup, RANDOM(3.0f, 4.0f));
            pickup->excludeMask = kLayer00000001.Plus(kLayer00000020);
        }
    }
}

// Hides the effects that are attached to the enemy.
void CEnemy__HideEffects(CEnemy* self)
{
    self->effectsShown = 0;
    Attacher__SetEnabledForOwner(self, 0);
}

// Shows them again.
void CEnemy__ShowEffects(CEnemy* self)
{
    self->effectsShown = 1;
    Attacher__SetEnabledForOwner(self, 1);
}
}

// Attaches an effect to the middle of a bone. A macro, because an inline function would keep the numbers in registers.
#define ATTACH_TO_BONE(effect, bone) \
    (void*)Attacher__AttachEmitterToBone(effect, (char*)self, CActor__GetBoneById(self, CActor__GetBoneMatrixAlt(self, bone)), 0.0f, 0.5f)

extern "C" {
// Attaches the glow of the joints to arms and legs of a grunt or a shaman. The color is only for the grunt: 1 green, 2 blue,
// -1 none.
void CEnemy__AttachJointEffects(CEnemy* self, int color)
{
    char effect[50];
    memset(effect, 0, sizeof(effect));
    if (color != -1) {
        switch (color) {
        case 0: strcpy(effect, "WoodyJointSm_Basic"); break;
        case 1: strcpy(effect, "woodyjoint_green"); break;
        case 2: strcpy(effect, "woodyjoint_blue"); break;
        default: strcpy(effect, "WoodyJointSm_Basic"); break;
        }
    }
    switch (self->kind) {
    case ENEMY_GRUNT:
        self->trails[0] = ATTACH_TO_BONE(effect, "bicepright");
        self->trails[1] = ATTACH_TO_BONE(effect, "bicepleft");
        self->trails[2] = ATTACH_TO_BONE(effect, "thighright");
        self->trails[3] = ATTACH_TO_BONE(effect, "thighleft");
        break;
    case ENEMY_WARRIOR:
        break;
    case ENEMY_SHAMAN:
        self->trails[0] = ATTACH_TO_BONE("WoodyJoint_Shaman", "bicepright");
        self->trails[1] = ATTACH_TO_BONE("WoodyJoint_Shaman", "bicepleft");
        self->trails[2] = ATTACH_TO_BONE("WoodyJoint_Shaman", "thighright");
        self->trails[3] = ATTACH_TO_BONE("WoodyJoint_Shaman", "thighleft");
        break;
    }
}

// The glow of the eyes of a grunt. It shows while the grunt is drawn, within 10 units and looks the same way as the camera
// axis; it flickers and fades from 5 units on. eyeGlowShown is set while it shows, eyeGlowPhase is the phase of the flicker.
void CEnemy__UpdateEyeGlow(CEnemy* self)
{
    float distSq = LenSq(((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->pos - self->Pos());
    if ((self->ts->flags & kInstanceHidden) || self->ts->info->drawnFrame != lbl_803D6A94[0] || distSq > 100.0f) {
        if (self->eyeGlowShown) {
            SetParticleColor((U32)self->eyeGlow[0], lbl_804050CC);
            SetParticleColor((U32)self->eyeGlow[1], lbl_804050CC);
            self->eyeGlowShown = 0;
        }
        return;
    }
    float dt = gTime.dt;
    self->eyeGlowPhase += dt * RANDOM(1.5f, 4.0f);
    if (!self->eyeGlowShown) self->eyeGlowPhase = 0.0f;
    Mtx44 head;
    head.Mul(*(const Mtx44*)CActor__GetBoneById(self, lbl_804050C4), self->ts->mtx);
    Vec3f dir(head.Fwd());
    if (Dot(dir, ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->cameraToWorld.Fwd()) <= 0.0f) {
        SetParticleColor((U32)self->eyeGlow[0], lbl_804050CC);
        SetParticleColor((U32)self->eyeGlow[1], lbl_804050CC);
        return;
    }
    dir.Normalize();
    float alpha = 127.5f;
    float dist = sqrtf(distSq);
    if (dist > 5.0f) alpha *= (dist - 5.0f) * 0.2f * -0.8f + 1.0f;
    for (int i = 0; i < 2; i++) {
        if (!eyesAreSet) {
            Vec3f* eye = eyes;
            eye->Set(0.06f, 0.89f, 0.18f);
            (++eye)->Set(-0.06f, 0.89f, 0.18f);
            eyesAreSet = 1;
        }
        SetParticlePos((U32)self->eyeGlow[i], head.TransformOnce(eyes[i]));
        SetParticleDir((U32)self->eyeGlow[i], dir);
        lbl_804050D0.a = (U8)(int)(alpha * __builtin_fabsf(sinf(self->eyeGlowPhase)));
        SetParticleColor((U32)self->eyeGlow[i], lbl_804050D0);
    }
    self->eyeGlowShown = 1;
}
}

static inline BodyPart*& Parts(CEnemy* self) { return OFF(BodyPart*, self, 0xA78); }
static inline const Vec3f& Vel(const CActor* actor) { return actor->vel; }
static inline void SetYZX(Vec3f& v, float x, float y, float z) { v.y = y; v.z = z; v.x = x; }

// A part flies off a bone with an effect. x, y, z is its velocity relative to the enemy. Macros, because inline functions
// would load the numbers in another order.
#define THROW_PART(bone, model, effect, x, y, z) \
    pos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, bone)); \
    ZeroVec(vel); \
    SetYZX(vel, x, y, z); \
    vel = vel * self->Rot(); \
    vel = vel + Vel(self); \
    CEnemy__SpawnBodyPart(self, model, &pos, &vel); \
    Parts(self)->endTime = gTime.prevTime + 1.5f; \
    CShatterPieces__AttachEmitter(Parts(self)->body, effect)

extern "C" {
// Breaks one of the tikimen into its parts. Those of a grunt fly away from whoever hit it, faster with more power.
void CEnemy__BreakApart(CEnemy* self, float power)
{
    Vec3f pos;
    Vec3f vel;
    Mtx33 frame;
    if (self->hit.by) {
        Vec3f away;
        away = self->Pos() - self->hit.by->Pos();
        Matrix3__FromDirection(&frame, &away, 2, 1, 1);
    } else {
        frame.SetIdentity();
    }
    switch (self->kind) {
    case ENEMY_SHAMAN:
        THROW_PART("head", "TikimenShaman_Head_A", "WoodyGruntFlame", 1.5f, 2.0f, -1.0f);
        THROW_PART("head", "TikimenShaman_Head_B", "WoodyGruntFlame", -1.5f, 2.0f, -1.5f);
        THROW_PART("head", "TikimenShaman_Head_C", "WoodyGruntFlame", -2.5f, 1.0f, -1.0f);
        THROW_PART("head", "TikimenShaman_Head_D", "WoodyGruntFlame", 2.5f, 1.0f, -1.0f);
        break;
    case ENEMY_WARRIOR:
        THROW_PART("spine1", "TikimenWarrior_Body_A", "ThwarkTossChargedUp", -1.0f, 6.0f, -5.0f);
        THROW_PART("spine1", "TikimenWarrior_Body_B", "ThwarkTossChargedUp", 3.0f, 4.0f, -5.0f);
        THROW_PART("spine1", "TikimenWarrior_Body_C", "ThwarkTossChargedUp", 3.0f, 6.0f, -5.5f);
        THROW_PART("footleft", "TikimenWarrior_FootLeft_a", "ThwarkTossChargedUp", 3.25f, 4.5f, -3.25f);
        THROW_PART("footleft", "TikimenWarrior_FootLeft_b", "ThwarkTossChargedUp", -3.25f, 4.5f, -3.25f);
        THROW_PART("footright", "TikimenWarrior_FootRight_a", "ThwarkTossChargedUp", -2.25f, 5.5f, -3.25f);
        THROW_PART("footright", "TikimenWarrior_FootRight_b", "ThwarkTossChargedUp", 2.25f, 5.5f, -3.25f);
        THROW_PART("handright", "TikimenWarrior_HandRight", "ThwarkTossChargedUp", -2.25f, 4.5f, -5.25f);
        THROW_PART("handleft", "TikimenWarrior_HandLeft", "ThwarkTossChargedUp", 2.25f, 4.5f, -5.25f);
        break;
    case ENEMY_GRUNT:
        if (self->hit.by && kClass_Enemy[0].Is(self->hit.by->type.value) && ((CEnemy*)self->hit.by)->kind == ENEMY_WARRIOR)
            power = 1.5f;
        pos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "head"));
        vel.Set(0.0f, power * 4.0f, power);
        vel = vel * frame;
        CEnemy__SpawnBodyPart(self, "TikimenGrunt_Head", &pos, &vel);
        Parts(self)->endTime = gTime.prevTime + 1.5f;
        pos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "jaw"));
        vel.Set(0.0f, power * 5.0f, power * 2.0f);
        vel = vel * frame;
        CEnemy__SpawnBodyPart(self, "TikimenGrunt_Mouth", &pos, &vel);
        Parts(self)->endTime = gTime.prevTime + 2.0f;
        pos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "pelvis"));
        vel.Set(0.0f, power * 3.0f, power);
        vel.x = RANDOM(-1.0f, 1.0f) * power;
        vel = vel * frame;
        CEnemy__SpawnBodyPart(self, "TikimenGrunt_Pelvis", &pos, &vel);
        Parts(self)->endTime = gTime.prevTime + 2.0f;
        pos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "club"));
        vel.x = 0.0f; vel.y = power * 2.0f; vel.z = 0.0f;
        vel.x = RANDOM(-1.0f, 1.0f) * power;
        vel = vel * frame;
        CEnemy__SpawnBodyPart(self, "TikimenGrunt_Club", &pos, &vel);
        Parts(self)->endTime = gTime.prevTime + 1.5f;
        if (self->shield) {
            pos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "shield"));
            vel.x = 0.0f; vel.z = 0.0f; vel.y = power * 4.0f;
            vel.x = RANDOM(-1.0f, 1.0f) * power;
            vel.z = power * 0.5f;
            vel = vel * frame;
            CEnemy__SpawnBodyPart(self, "TikimenGrunt_Shield", &pos, &vel);
        }
        break;
    }
}
}

static inline bool IsGone(const CActor* actor)
{
    bool gone = false;
    if (actor->dying && actor->holdCount <= 0) gone = true;
    return gone;
}
static inline void FadeOut(CShatterPieces* body, float seconds)
{
    if (!body->fading) body->timeLeft = 0.0f;
    body->fadeTime = seconds;
}
static inline void SetMass(CRigidBody* body, float mass)
{
    body->mass = mass;
    body->invMass = 1.0f / mass;
}

extern "C" {
// Lets go of all body parts, which then fade out.
void CEnemy__ReleaseBodyParts(CEnemy* self, float fadeTime)
{
    if (!Parts(self)) return;
    do {
        BodyPart* next = Parts(self)->next;
        if (Parts(self)->body && !IsGone(Parts(self)->body)) FadeOut(Parts(self)->body, fadeTime);
        MemFree(Parts(self));
        Parts(self) = next;
    } while (Parts(self));
}

// Makes a body part, first in the list of the enemy. It stays until CEnemy__ReleaseBodyParts.
// The gravity set here is the one of all rigid bodies.
void CEnemy__SpawnBodyPart(CEnemy* self, const char* model, const Vec3f* pos, const Vec3f* vel)
{
    Vec3f v(0.0f, 0.0f, 0.0f);
    BodyPart* part = (BodyPart*)MemAlloc(sizeof(BodyPart), 8);
    if (!part) return;
    ModelRef* ref = (ModelRef*)LoadModelDBL(&gDataPath, (char*)model, 0, 0);
    CShatterPieces* body = new CShatterPieces(ref, *pos, self->rot, *vel, v, 3.39e38f, 1, 1, 0.0f);
    part->body = body;
    Cast__AddNonProtagonist((char*)gActorMgr, body);
    part->next = Parts(self);
    Parts(self) = part;
    part->body->saveKey = 0x40000000;
    SetY(v, -25.0f);
    Physics__SetGravity(v);
    SetMass(Parts(self)->body, 25000.0f);
}

// Throws off the last of the helpers that ride on the enemy. gunkHits is their number here.
void CEnemy__ThrowHelper(CEnemy* self)
{
    if (self->gunkHits <= 0) return;
    self->gunkHits--;
    Attacher__FreeById(self->trails[self->gunkHits]);
    self->trails[self->gunkHits] = 0;
    CEnemy* helper = self->helpers[self->gunkHits];
    CActor__StartAnimation(helper, 0x1600, 1, 0, 0);
    AnimPlayer__SetRate((char*)&helper->ts->players[0], 1.0f);
    helper->rot.Assign(self->rot);
    Vec3f vel, unused;                  // unused only shows in the size of the frame
    ZeroVec(vel);
    SetY(vel, 3.0f);
    SetZ(vel, -2.0f);
    vel.x = RANDOM(-3.0f, 3.0f);
    vel = vel * helper->rot;
    helper->vel = vel;
}

// A blow on the ground at `at`: hits the target when it is within radius and not more than 0.5 above, and sends an area
// attack of the kind 0x32 to the other actors.
void CEnemy__GroundBlow(CEnemy* self, Vec3f* at, float radius, float damage)
{
    Vec3f d;
    d = self->goal - *at;
    ShakeCamera(0.75f, 0.2f, 20.0f, 3.0f, 15.0f, gCameraMgr, *at);
    ParticleEffect__Spawn("AxeSwing", at, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    Sfx__Play3DAtPos("g_egg_xpld", &self->CActor::pos, 0);
    if (LenXZ(d) < radius && Y(self->goal) - at->y < 0.5f) {
        BlastEvent blast;
        blast.pos = *at;
        blast.innerRadius = damage;
        blast.radius = radius;
        blast.power = 0.25f;
        blast.knockUp = 1;
        CEventDispatcher__SendTo(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_TO_LEVEL | EVENT_BLAST, (int)&blast, self,
                                self->target);
    }
    AreaAttackEvent attack;
    attack.pos = *at;
    attack.range = radius;
    attack.unk_14 = 362.0f;
    attack.unk_C = 1.0f;
    attack.kind = 0x32;
    attack.unk_18 = YawN(d);
    attack.found = 0;
    attack.unk_24 = 0.0f;
    attack.unk_28 = 0.0f;
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_AREA_ATTACK, (int)&attack, self, 0);
}
}
