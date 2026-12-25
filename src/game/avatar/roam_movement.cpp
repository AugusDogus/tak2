// The avatar on foot: which state of the roam mode runs, and how the avatar turns, moves and falls in one time step.
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/query.h"
#include "game/world.h"
#include "game/inline/avatar_helpers.h"
#include "game/inline/helpers.h"

static inline void Read(CAvatar* a, AvatarGoal& goal) { a->goal->Get(&goal); }
static inline void Store(CAvatar* a, AvatarGoal& goal) { a->goal->Set(&goal); }
static inline void SetControl_RoamMovement(CAvatar* a, int on) { S32 v = on; a->control->Set(&v); }
// The avatar does not collide with this actor, and is told when it is removed.
static inline void IgnoreActor(CAvatar* a, CActor* other)
{
    a->ignoreActor = other;
    if (other) other->deathEvents |= EVENT_TO_AVATARS;
}
static inline CActor* NoCollide(CAvatar* a) { return CAvatar__GetNoCollideActor(a); }
static inline ActorInterface* Body(CActor* a) { return a->collision; }
static inline bool IsActive(const AvatarRoamTrampoline& t) { return t.step != 0; }
static inline void SetYaw(CAvatar* a, float yaw) { a->yaw = yaw; }

// Picks the first state: on the way to a goal, on a trampoline, after a wall splat, or the walking state of the guise.
AvatarState* AvatarModeRoam::Begin()
{
    trackFeet = 0;
    footLift = 0.0f;
    groundPos = avatar->pos;
    goalYaw = avatar->yaw;
    AvatarGoal target;
    int launched = 0;
    Read(avatar, target);
    if (target.kind) launched = AvatarRoamGoTo__Launch(&goTo, &target);
    S32 underControl = 1;
    if (!launched) avatar->isOnGround->Get(&onGround);
    else onGround = 0;
    if (onGround) {
        RayHit hit;
        avatar->groundHit->Get(&hit);
        if (hit.surface == 0xff || !(hit.normal.y >= 1e-6f)) {
            onGround = 0;
        } else {
            AvatarModeRoam__SetGround(this, hit.actor);
            AvatarModeRoam__SetGroundPlane(this, &hit);
            avatar->control->Set(&underControl);
        }
    }
    if (!onGround) {
        AvatarModeRoam__SetGround(this, 0);
        heightAboveGround = 0.0f;
        avatar->control->Get(&underControl);
    }
    if (startWithoutControl) {
        underControl = 0;
        startWithoutControl = 0;
    }
    ZeroVec(push);
    fallDrag = 0.0f;
    smoothVerticalSpeed = avatar->vel.y;
    harmfulSurface = -1;
    harmfulSurfaceTime = 0.0f;
    landed = 0;
    leftGround = 0;
    jumpStarted = 0;
    jumpTurnDue = 0;
    doubleJumping = 0;
    midAirDashing = 0;
    if (avatar->tripFlags & AVATAR_TRIP_TRAMPOLINE) {
        // Back to the camera height from before the trampoline, read from a copy of the whole state.
        FollowCamera* camera = (FollowCamera*)CameraStack__Find(&avatar->camera->stack, kFollowCam);
        AvatarRoamTrampoline saved(((AvatarModeRoam*)(AvatarMode*)avatar->modes[AVATAR_MODE_ROAM])->trampoline);
        FollowCamera__SetHeight(camera, 0, saved.savedCameraHeight);
    }
    avatar->tripFlags &= ~AVATAR_TRIP_TRAMPOLINE;
    AvatarModeRoam__StopFootFire(this);
    if (launched) {
        underControl = 0;
        avatar->control->Set(&underControl);
        next = &goTo;
    } else if (ground && IsType(ground, kClass_Trampoline)) next = &web;
    else if (!underControl) next = &wallSplat;
    else {
        int guise = avatar->inventory->guise;
        if (guise == AVATAR_ITEM_SQUIRREL) next = &squirrel;
        else if (guise == AVATAR_ITEM_BEAR) next = &bear;
        else if (guise == AVATAR_ITEM_BOAR) next = &boar;
        else if (guise == AVATAR_ITEM_FROG) next = &frog;
        else if (guise == AVATAR_ITEM_CHICKEN_SUIT) next = &chicken;
        else if (guise == AVATAR_ITEM_GUARDIAN) next = &guardian;
        else next = &standard;
    }
    state = next;
    CActor__SetAnimScriptVarInt((CAvatar*)avatar, "onGround", Bool(onGround), 0);
    CActor__SetAnimScriptVarInt((CAvatar*)avatar, "underControl", Bool(underControl), 0);
    AvatarSetScriptVarFloat(avatar, "turnRate", 0.0f, 0);
    AvatarSetScriptVarFloat(avatar, "longitudinalSpeed", 0.0f, 0);
    AvatarSetScriptVarFloat(avatar, "verticalSpeed", 0.0f, 0);
    CActor__SetAnimScriptVarInt((CAvatar*)avatar, "jujuOn", 0, 0);
    lastFootprintFoot = 0;
    state->Begin();
    state->moving = 0;
    if (state == &sheep) IgnoreActor(avatar, avatar->held);
    else IgnoreActor(avatar, NoCollide(avatar));
    return state;
}

// Ends a stun and a thwark charge, and stops the state.
void AvatarModeRoam::End()
{
    if (avatar->stunTime > 0.0f) {
        avatar->stunTime = gTime.dt;
        UpdateAppear();
    }
    footLift = 0.0f;
    avatar->tripFlags &= ~AVATAR_TRIP_ROPE;
    state->End();
    AvatarModeRoam__SetGround(this, 0);
    SetControl_RoamMovement(avatar, 1);
    CAvatar__SetNoCollideActor(avatar, 0);
    avatar->ignoreActor = 0;
    Avatar__SetThwarkState(avatar, 0);
    Avatar__ShowWeaponBone((CAvatar*)avatar, 3, 0);
    int emitter = AvatarGetScriptVarInt((CAvatar*)avatar, "thwarkChargeEmitterHandle", 0);
    if (emitter != 0) {
        Attacher__FreeById(emitter);
        CActor__SetAnimScriptVarInt((CAvatar*)avatar, "thwarkChargeEmitterHandle", 0, 0);
    }
    Avatar__ResetBolas((CAvatar*)avatar);
}

int AvatarModeRoam::WantsControl() { return 1; }

// Changes the state: a new goal, a trampoline or another guise. A dead avatar only gets the wall splat.
AvatarState* AvatarModeRoam::Continue()
{
    AvatarGoal target;
    Read(avatar, target);
    if (target.kind) {
        if (AvatarRoamGoTo__Launch(&goTo, &target)) {
            SetControl_RoamMovement(avatar, 0);
            onGround = 0;
            AvatarModeRoam__SetGround(this, 0);
            heightAboveGround = 0.0f;
            CActor__SetAnimScriptVarInt((CAvatar*)avatar, "onGround", 0, 0);
            CActor__SetAnimScriptVarInt((CAvatar*)avatar, "underControl", 0, 0);
            next = &goTo;
        }
        target.kind = AVATAR_GOAL_NONE;
        Store(avatar, target);
    }
    if (ground && IsType(ground, kClass_Trampoline)) next = &web;
    if (IsActive(trampoline)) next = &trampoline;
    if (next == &standard || next == &squirrel || next == &chicken ||
        next == &bear || next == &boar || next == &frog ||
        next == &transform || next == &guardian) {
        int guise = avatar->inventory->guise;
        if (guise == AVATAR_ITEM_SQUIRREL) next = &squirrel;
        else if (guise == AVATAR_ITEM_BEAR) next = &bear;
        else if (guise == AVATAR_ITEM_BOAR) next = &boar;
        else if (guise == AVATAR_ITEM_FROG) next = &frog;
        else if (guise == AVATAR_ITEM_CHICKEN_SUIT) next = &chicken;
        else if (guise == AVATAR_ITEM_GUARDIAN) next = &guardian;
        else next = &standard;
    } else if (next == &goTo) {
        if (avatar->inventory->guise == AVATAR_ITEM_SQUIRREL) next = &squirrel;
    }
    if (next != state && (avatar->healthState <= 2 || next == &wallSplat)) {
        state->End();
        next->Begin();
        state = next;
    }
    if (state == &sheep) IgnoreActor(avatar, avatar->held);
    else IgnoreActor(avatar, NoCollide(avatar));
    return state;
}

extern "C" {
static inline float BoneHeight(CAvatar* a, int bone) { return CActor__GetBoneEndModelPos(a, bone).Ref().y; }

// Every frame: what the animation script allows, and how far the animation lifts the feet off the bottom of the body. The lift
// is only measured while trackFeet is set.
void AvatarModeRoam__UpdateScriptLimits(AvatarModeRoam* self)
{
    self->rotationLocked = !AvatarGetScriptVarInt((CAvatar*)self->avatar, "rotationAllowed", 0);
    self->translationLocked = !AvatarGetScriptVarInt((CAvatar*)self->avatar, "translationAllowed", 0);
    self->onGroundLastFrame = self->onGround;
    float lift = 0.0f;
    if (self->trackFeet) {
        lift = BoneHeight(self->avatar, self->toesLeftBone);
        float h = BoneHeight(self->avatar, self->toesRightBone);
        if (h < lift) lift = h;
        h = CAvatar__GetCenterHeight(self->avatar);
        if (h < lift) lift = h;
        if (lift < 0.0f) lift = 0.0f;
    }
    float old = self->footLift;
    self->footLift = lift;
    self->footLiftChange = lift - old;
}

// Start of a step: keeps the ground of the last step, and place, facing and velocity of the avatar relative to it.
void AvatarModeRoam__BeginStep(AvatarModeRoam* self)
{
    self->wasOnGround = self->onGround;
    self->oldGroundPos = self->groundPos;
    self->goalSpeedKept = 1;
    self->oldGround = self->ground;
    self->oldHeightAboveGround = self->heightAboveGround;
    if ((S16)ts_GetCurrentScript((ts_Actor*)self->avatar->ts, 0) == AVATAR_ANIM_SWING) {
        if (self->goalSpeed > 2.0f) self->goalSpeed = 2.0f;
    }
    self->stepGoalSpeed = self->goalSpeed;
    if (self->wasOnGround) {
        self->avatar->tripFlags &= ~AVATAR_TRIP_ROPE;
        self->oldSurface = self->surface;
        CActor* on = self->ground;
        if (on) {
            float rate = self->avatar->stepAngVel.y;
            Vec3f v = on->angVel * on->rot;
            self->localTurnRate = rate - v.Ref().y;
            ActorInterface* body = Body(on);
            v = self->avatar->stepRot.Fwd();
            self->localFacing = body->WorldToLocalDir(v);
            self->localPos = body->WorldToLocalPoint(self->oldGroundPos);
            self->localNormal = body->WorldToLocalDir(self->groundNormal);
            v = body->GetPointVelocity(self->oldGroundPos);
            v = self->avatar->stepVel - v;
            v -= self->groundNormal * Dot(v, self->groundNormal);
            self->localMove = body->WorldToLocalDir(v);
        } else {
            self->localMove =
                self->avatar->stepVel - self->groundNormal * (self->avatar->stepVel * self->groundNormal).Ref().Sum();
            self->localNormal = self->groundNormal;
        }
    }
    if (self->rotationLocked) self->yawMode = AVATAR_YAW_FIXED;
    if (self->translationLocked) self->speedMode = AVATAR_SPEED_FALL;
}

// Where the ground has taken the avatar since then: position, movement along the ground, ground normal, heading, turn rate,
// and the velocity and turn rate of the ground there. Returns 0 in the air, also if the ground has tipped over.
int AvatarModeRoam__FollowGround(AvatarModeRoam* self, Vec3f* pos, Vec3f* move, Vec3f* normal, F32* yaw, F32* turnRate,
    Vec3f* groundVel,
    F32* groundTurnRate)
{
    int standing = self->wasOnGround;
    ActorInterface* body = 0;
    if (standing && self->oldGround) {
        body = Body(self->oldGround);
        *normal = body->LocalToWorldDir(self->localNormal);
        if (!(normal->y >= 1e-6f)) {
            standing = 0;
            body = 0;
        }
    }
    if (body) {
        *pos = body->LocalToWorldPoint(self->localPos);
        *move = body->LocalToWorldDir(self->localMove);
        Vec3f facing = self->localFacing * self->oldGround->rot;
        if (!(Y(facing) >= 0.9999f) && !(Y(facing) <= -0.9999f)) *yaw = YawN(facing);
        else *yaw = self->avatar->stepYaw;
        Vec3f spin = self->oldGround->angVel * self->oldGround->rot;
        *groundTurnRate = spin.y;
        *turnRate = spin.y + self->localTurnRate;
        AvatarModeRoam__GetActorVelocityAt(self, self->oldGround, pos, groundVel);
    } else {
        *pos = self->oldGroundPos;
        *yaw = self->avatar->stepYaw;
        *turnRate = self->avatar->stepAngVel.y;
        ZeroVec(*groundVel);
        *groundTurnRate = 0.0f;
        if (standing) {
            *normal = self->localNormal;
            *move = self->localMove;
        }
    }
    return standing;
}

// AVATAR_YAW_SPRING: one implicit step of a damped spring that turns the avatar from yaw towards goalYaw, with goalYawRate as the
// wanted turn rate.
void AvatarModeRoam__YawSpring(AvatarModeRoam* self, F32 dt, F32 yaw, F32 rate, F32 timeConstant, F32 damping)
{
    float error = self->goalYaw - yaw;
    error = WrapPi(error);
    float t = self->yawTimeScale * dt;
    float den = timeConstant * timeConstant + 2.0f * damping * timeConstant * t + t * t;
    float num = (2.0f * damping * self->goalYawRate * t + rate * timeConstant) * timeConstant + error * t * self->yawTimeScale;
    if (IsZero(den, num))
        self->avatar->angVel.Zero();
    else
        self->avatar->angVel.Set(0.0f, num / den, 0.0f);
    SetYaw(self->avatar, WrapPi(self->avatar->angVel.y * t + yaw));
}

// AVATAR_YAW_SET
void AvatarModeRoam__YawSet(AvatarModeRoam* self)
{
    self->avatar->angVel.Zero();
    self->avatar->yaw = self->goalYaw;
}

// AVATAR_YAW_RATE
void AvatarModeRoam__YawRate(AvatarModeRoam* self, F32 dt)
{
    self->avatar->angVel.Set(0.0f, self->goalYawRate, 0.0f);
    float yaw = self->goalYawRate * dt + self->avatar->stepYaw;
    SetYaw(self->avatar, WrapPi(yaw));
}

// AVATAR_YAW_RATE_ON_GROUND
void AvatarModeRoam__YawRateOnGround(AvatarModeRoam* self, F32 dt, F32 yaw, F32 groundTurnRate)
{
    self->avatar->angVel.Set(0.0f, groundTurnRate + self->goalYawRate, 0.0f);
    float t = self->goalYawRate * dt + yaw;
    SetYaw(self->avatar, WrapPi(t));
}

// AVATAR_YAW_NO_RATE
void AvatarModeRoam__YawNoRate(AvatarModeRoam* self) { self->avatar->angVel.Zero(); }

// AVATAR_YAW_FIXED
void AvatarModeRoam__YawWithGround(AvatarModeRoam* self, F32 yaw, F32 groundTurnRate)
{
    self->avatar->angVel.Set(0.0f, groundTurnRate, 0.0f);
    self->avatar->yaw = yaw;
}

// Push on the ground: direction laid into the ground, times the speed that comes from goalSpeed and the speed so far.
void AvatarModeRoam__PushOnGround(AvatarModeRoam* self, F32 dt, Vec3f* direction, Vec3f* normal, Vec3f* move, F32 timeConstant)
{
    self->push = *direction;
    float rise = 0.0f;
    rise -= self->push.x * normal->x;
    rise -= Z(self->push) * normal->z;
    SetY(self->push, rise / normal->y);
    NormFast(self->push);
    float sum = dt + timeConstant;
    if (!IsZero(sum, 1.0f)) {
        self->push *= 1.0f / sum * (dt * self->goalSpeed + timeConstant * Dot(*move, self->push));
    } else {
        ZeroVec(self->push);
    }
}

// Step on the ground. The force that is needed to follow the push is limited by the friction of the surface; pos is the
// place to which the ground has taken the avatar.
void AvatarModeRoam__StepOnGround(AvatarModeRoam* self, F32 dt, Vec3f* normal, Vec3f* move, Vec3f* pos, Vec3f* step)
{
    TraceMovement("Translation On Ground");
    float half = dt * 0.5f;
    Vec3f mean = (self->push + *move) * half;
    Vec3f force(0.0f, self->avatar->tuning.Gravity, 0.0f);
    float dt2 = dt * dt;
    if (!IsZero(dt2, 2.0f))
        force += (*pos + mean - self->oldGroundPos - self->avatar->stepVel * dt) * (2.0f / dt2);
    float pressure = (force * *normal).Ref().Sum();
    if (!(pressure > 0.0f)) {
        force.x = 0.0f;
        force.y = 0.0f;
        force.z = 0.0f;
    } else {
        F32 stickFriction;
        F32 slideFriction;
        AvatarRoamTuning__GetFriction(&self->tuning, self->oldSurface, &stickFriction, &slideFriction);
        Vec3f up = *normal * pressure;
        Vec3f along = force - up;
        float len = along.Length();
        if (!(len <= stickFriction * pressure)) {
            if (!IsZero(len, pressure)) {
                along *= slideFriction * (pressure / len);
                force = up + along;
            }
        }
    }
    if (!(force.y <= 0.0f)) force.y = -self->avatar->tuning.Gravity;
    else force.y = force.y - self->avatar->tuning.Gravity;
    force *= dt * 0.5f;
    Vec3f vel = force + self->avatar->stepVel;
    if (self->dampSideways) {
        force.x *= 0.1f;
        force.z *= 0.1f;
    }
    self->avatar->vel = force + vel;
    *step = vel * dt;
}

// Push in the air.
void AvatarModeRoam__PushInAir(AvatarModeRoam* self, F32 dt, Vec3f* direction) { self->push = *direction * self->goalSpeed; }

// Step in the air. If it ends below the surface of the water, the avatar falls to the surface and moves on in the water for
// the rest of the time.
void AvatarModeRoam__StepInAir(AvatarModeRoam* self, Vec3f* step, F32 dt, F32 timeConstant)
{
    F32 drop, speed, acceleration;
    TraceMovement("Translation In Air");
    speed = self->avatar->vel.y;
    AvatarModeRoam__AirStepY(self, &drop, &speed, &acceleration, dt);
    step->y = drop;
    self->avatar->vel.y = speed;
    F32 water;
    int id;
    if (Water__FindSurfaceNear(&self->avatar->stepPos, &water, &id, 0, -200000.0f, 200000.0f)) {
        if (!(water <= self->avatar->stepPos.Ref().y + step->y)) {
            Vec3f fall;
            fall.Zero();
            Vec3f vel = self->avatar->stepVel;
            float rest = dt;
            if (!(self->avatar->stepPos.Ref().y <= water)) {
                float v0 = self->avatar->stepVel.Ref().y;
                float t = -v0 - sqrtf(v0 * v0 - 2.0f * acceleration * (self->avatar->stepPos.Ref().y - water));
                if (IsZero(acceleration, t)) t = (self->avatar->stepPos.y - water) / self->avatar->stepVel.y;
                else t = t / acceleration;
                drop = fall.Ref().y;
                speed = vel.y;
                AvatarModeRoam__AirStepY(self, &drop, &speed, &acceleration, t);
                SetY(fall, drop);
                vel.y = speed;
                AvatarModeRoam__AirStepXZ(self, t, timeConstant, &fall, &vel);
                rest = dt - t;
            }
            Vec3f swim;
            if (AvatarModeSwim__DragStep(&self->avatar->swimMode, &vel, rest, &swim, &self->avatar->vel, 0)) {
                *step = fall + swim;
                return;
            }
        }
    }
    AvatarModeRoam__AirStepXZ(self, dt, timeConstant, step, &self->avatar->vel);
}

// Sideways part of a step in the air: the velocity approaches the push.
void AvatarModeRoam__AirStepXZ(AvatarModeRoam* self, F32 dt, F32 timeConstant, Vec3f* step, Vec3f* vel)
{
    float s = dt + timeConstant;
    if (IsZero(s, 1.0f)) {
        *vel = self->avatar->stepVel;
        step->Zero();
    } else {
        s = 1.0f / s;
        vel->x = s * (timeConstant * self->avatar->stepVel.x + dt * self->push.x);
        vel->z = s * (timeConstant * self->avatar->stepVel.z + dt * self->push.z);
        step->x = dt * vel->x;
        step->z = dt * vel->z;
    }
}

// Vertical part of a step in the air: gravity, and fallDrag on the way down.
void AvatarModeRoam__AirStepY(AvatarModeRoam* self, F32* drop, F32* speed, F32* acceleration, F32 dt)
{
    *acceleration = -self->avatar->tuning.Gravity;
    if (self->avatar->stepVel.y < 0.0f) *acceleration -= self->fallDrag * self->avatar->stepVel.y;
    *speed = *acceleration * dt + self->avatar->stepVel.y;
    float half = dt * 0.5f;
    *drop = (*acceleration * half + self->avatar->stepVel.y) * dt;
}

// AVATAR_SPEED_FALL
void AvatarModeRoam__StepFall(AvatarModeRoam* self, Vec3f* step, F32 dt)
{
    self->avatar->vel.Set(0.0f, -self->avatar->tuning.Gravity * dt + self->avatar->stepVel.y, 0.0f);
    float half = dt * -0.5f;
    step->Set(0.0f, (self->avatar->tuning.Gravity * half + self->avatar->stepVel.y) * dt, 0.0f);
    self->push.Zero();
}

// AVATAR_SPEED_FALL_WITH_GROUND
void AvatarModeRoam__StepFallWithGround(AvatarModeRoam* self, F32 dt, Vec3f* pos, Vec3f* groundVel, Vec3f* step)
{
    self->avatar->vel.Set(groundVel->x, -self->avatar->tuning.Gravity * dt + self->avatar->stepVel.y, groundVel->z);
    float half = dt * -0.5f;
    step->Set(pos->x - self->oldGroundPos.x, (self->avatar->tuning.Gravity * half + self->avatar->stepVel.y) * dt,
        pos->z - self->oldGroundPos.z);
    self->push.Zero();
}

// AVATAR_SPEED_STOP
void AvatarModeRoam__StepStop(AvatarModeRoam* self, Vec3f* step)
{
    self->avatar->vel.Zero();
    step->Zero();
    self->push.Zero();
}

// AVATAR_SPEED_WITH_GROUND
void AvatarModeRoam__StepWithGround(AvatarModeRoam* self, Vec3f* pos, Vec3f* groundVel, Vec3f* step)
{
    self->avatar->vel = *groundVel;
    *step = *pos - self->oldGroundPos;
    self->push.Zero();
}
}

static inline void SetZero(Vec3f& v) { v.Set(0.0f, 0.0f, 0.0f); }
// The class test with accessors: they decide the order in which the class id is loaded.
static inline U32 Mask(const TypeId* id) { return id->mask; }
static inline U32 Type(const CStageEntity* e) { return e->type.value; }
static inline bool IsStatic(const CStageEntity* e, const TypeId* id) { return (Type(e) & id->mask) == id->value; }
static inline bool IsKind(const CStageEntity* e, const TypeId* id) { return (e->type.value & Mask(id)) == id->value; }

// A ray hit that is copied without the entity and the contact. Fill is RayHit::Fill in the form that the loop below needs.
struct GroundHit : RayHit {
    int Fill(RayShape& ray, PooledListChunk* list)
    {
        if (!list) { actor = 0; return 0; }
        U32 mode = ray.flags & kRayModeMask;
        if (mode == kRayAny) {
            int any = 1;
            actor = 0;
            if (!ray.hit) any = 0;
            return any;
        }
        if (mode == kRayAll) {
            actor = 0;
            return 1;
        }
        if (!ray.hit) { actor = 0; return 0; }
        contact = FindContact(list, ray);
        entity = contact->b;
        t = ray.t;
        pair = ray.hit;
        CollisionPair* p = pair;
        switch (p->kind) {
        case kPairRayMesh: {
            TriangleHit* h = BestHit((RayMeshPair*)p);
            actor = 0;
            pos = h->pos;
            normal = h->triangle->Normal();
            material = h->triangle->material;
            surface = h->triangle->surface;
            if (h->triangle->HasColor()) {
                hasColor = 1;
                color = h->triangle->Color();
                shade = h->triangle->Shade();
            } else {
                SetZero(Color());
                shade = 0.0f;
                hasColor = 0;
            }
            break;
        }
        case kPairRayObb:
            pos = ((RayObbPair*)p)->pos;
            normal = ((RayObbPair*)p)->normal;
            if (IsStatic(entity, kClass_Static)) {
                StaticBox* s = (StaticBox*)(ObbShape*)((RayObbPair*)p)->box;
                actor = 0;
                material = s->material;
                surface = s->surface;
            } else if (IsKind(entity, kClass_Protagonist)) {
                actor = (CActor*)(CStageEntity*)entity;
                material = -1;
                ActorInterface* a = Body(actor);
                if (!a) surface = 0xff;
                else surface = a->GetSurfaceType(pos, -Self(Normal()), -1);
            } else {
                actor = 0;
                material = -1;
                surface = 0xff;
            }
            break;
        case kPairRayAabb:
            pos = ((RayAabbPair*)p)->pos;
            normal = ((RayAabbPair*)p)->normal;
            actor = 0;
            material = -1;
            surface = 0xff;
            break;
        }
        return 1;
    }
    GroundHit& operator=(const GroundHit& o)
    {
        actor = o.actor;
        pos = o.pos;
        normal = o.normal;
        material = o.material;
        surface = o.surface;
        t = o.t;
        pair = o.pair;
        hasColor = o.hasColor;
        shade = o.shade;
        color = o.color;
        return *this;
    }
};
static inline float AirTurnTime(const AvatarRoamTuning& t) { return t.air->TurnTimeConstant; }
static inline float AirTurnDamping(const AvatarRoamTuning& t) { return t.air->TurnDampingFactor; }
// The operations of game/pool.h, with a function for each test. The number of instructions they expand to decides the stack
// slots in AvatarModeRoam__Step, so the originals of game/pool.h cannot be used there.
static inline int IsTop(const MarkPool* p, const PooledObject* n) { return n->end == p->top; }
static inline int IsEmpty(const MarkPool* p) { return p->last == -1; }
static inline int IsFirst(const PooledObject* n) { return n->prev == -1; }
static inline int IsTopmost(const PoolMark& m) { return m.next == 0; }
static inline void Free(MarkPool* p, PooledObject* n)
{
    if (IsTop(p, n)) {
        p->last = n->prev;
        if (IsEmpty(p)) {
            p->top = 0;
        } else {
            PooledObject* below = (PooledObject*)(p->base + p->last);
            p->top = below->end;
            below->next = p->top;
        }
    } else {
        ((PooledObject*)(p->base + n->next))->prev = n->prev;
        if (!IsFirst(n)) ((PooledObject*)(p->base + n->prev))->next = n->next;
    }
}
static inline void Delete(PooledObject* n)
{
    if (n->pool) {
        n->~PooledObject();
        Free(n->pool, n);
    } else {
        delete n;
    }
}
static inline void Release(PoolMark& m)
{
    if (m.node) {
        MarkPool* p = m.node->pool;
        if (&m == p->marks) p->marks = m.prev;
        m.prev->next = m.next;
        if (!IsTopmost(m)) m.next->prev = m.prev;
        m.node->~PooledObject();
        Free(p, m.node);
        m.Clear();
    }
}
static inline PooledListChunk* Find_RoamMovement(CCollisionMgr* world, CStageEntity* query)
{
    MarkPool* p = &world->pool;
    PooledListChunk* list = CCollisionMgr::NewResult(p);
    if (!list) return 0;
    world->Cast(list, p, query);
    if (!list->items) {
        Delete(list);
        list = 0;
    }
    return list;
}
static inline int Cast(CQueryLine& q, GroundHit& h) { return h.Fill(q.GetRay(), Find_RoamMovement(gCollision, &q)); }

static inline void FreeIgnored(CQuery& q)
{
    Release(q.mark);
    if (q.ignored) {
        IgnoreList* list = q.ignored;
        Delete(list);
    }
}
static inline void Ignore(CQuery& q, CActor* actor)
{
    if (q.ownsIgnored) FreeIgnored(q);
    if (q.ownShape) {
        q.selectShape = 0;
        q.ignoreActor = actor;
    }
    if (!actor) {
        q.ignored = 0;
        q.ownsIgnored = 0;
        return;
    }
    q.ignored = CQuery::MakeIgnoreList(gCollisionPool, actor, 0);
    q.ownsIgnored = 1;
    MarkPool* p = gCollisionPool;
    Release(q.mark);
    q.mark.Take(p);
}
static inline void StopIgnoring(CQuery& q)
{
    FreeIgnored(q);
    q.ignored = 0;
    q.ownsIgnored = 0;
}

// Horizontal part of a vector. Reads through references do not alias the stores to r.
static inline void Flat(Vec3f& r, const F32& x, const F32& z) { r.Set(x, 0.0f, z); }
static inline Vec3f Advance(Vec3f& p, const Vec3f& d) { p = p + d; return p; }
static inline Vec3f Retreat(Vec3f& p, const Vec3f& d) { p = p - d; return p; }
// The product has a name, so that its address stays in a register over the loop.
static inline float DotTemp(const Vec3f& a, const Vec3f& b)
{
    Vec3f p;
    Vec3f& r = p;
    r.Set(a.x * b.x, a.y * b.y, a.z * b.z);
    return r.Sum();
}
static inline int TurnsMoreThan(float turn, float degrees)
{
    if (__builtin_fabsf(turn) > kDegToRad * degrees) return 1;
    return 0;
}
static inline int IsLevel(int level) { return gWorld->setup->level == level; }
// The matrix of a rotation about y.
struct YawMatrix : Mtx33 {
    YawMatrix(float a) { SetRotY(a); }
};

// One time step on foot: turns by yawMode, gets the wanted step by speedMode, and sweeps three rays along it, from points in
// front of the avatar and at its sides. The avatar slides over ground it can walk on and stops at walls. Then looks for ground
// below the new position and sets velocity, position and the height of the body above the ground.
extern "C" void AvatarModeRoam__Step(AvatarModeRoam* self, F32 dt)
{
    Vec3f v = self->avatar->vel;
    SetY(v, 0.0f);
    float len = v.Length();
    float speed = len;
    self->stepTime = dt;
    AvatarModeRoam__SetGround(self, self->oldGround);
    Vec3f pos, move, normal, groundVel;
    F32 yaw, turnRate, groundTurnRate;
    int standing = AvatarModeRoam__FollowGround(self, &pos, &move, &normal, &yaw, &turnRate, &groundVel, &groundTurnRate);
    self->dampSideways = 0;
    float turn = WrapPi(self->goalYaw - yaw);
    if (!self->onGround) self->timeInAir += dt;
    else self->timeInAir = 0.0f;
    if (self->jumpStarted && self->jumpTurnDue) {
        // A jump or a dash began: turn the velocity towards goalYaw at once.
        self->jumpTurnDue = 0;
        turnRate = 0.0f;
        float heading = self->goalYaw;
        if (!self->doubleJumping) {
            if (__builtin_fabsf(turn) < kDegToRad * 120.0f && TurnsMoreThan(turn, 20.0f)) {
                speed = len * 0.7f;
                heading = turn * 0.35f + self->avatar->yaw;
            }
        } else if (!(self->avatar->tripFlags & AVATAR_TRIP_TRAMPOLINE)) {
            if (TurnsMoreThan(turn, 20.0f)) {
                speed = len * 0.5f;
                if (speed < 1.3f) speed = 1.3f;
                heading = turn * 0.8f + self->avatar->yaw;
            }
        } else {
            speed = 3.0f;
            if (TurnsMoreThan(turn, 20.0f)) heading = turn * 0.8f + self->avatar->yaw;
        }
        yaw = heading;
        self->avatar->yaw = heading;
        v.z = speed * cosf(heading);
        v.x = speed * sinf(heading);
        v.y = self->avatar->vel.y;
        self->avatar->stepVel = v;
        self->avatar->vel = v;
    }
    switch (self->yawMode) {
    case AVATAR_YAW_SPRING: {
        F32 timeConstant, damping;
        if (standing) {
            timeConstant = AvatarRoamTuning__GetTurnTimeConstant(&self->tuning, self->oldSurface);
            damping = AvatarRoamTuning__GetTurnDampingFactor(&self->tuning, self->oldSurface);
            AvatarModeRoam__AdjustGrippyTurn(self, &timeConstant, &damping, 1, 1, turn);
            AvatarModeRoam__YawSpring(self, dt, yaw, turnRate, timeConstant, damping);
        } else {
            timeConstant = AirTurnTime(self->tuning);
            damping = AirTurnDamping(self->tuning);
            AvatarModeRoam__AdjustGrippyTurn(self, &timeConstant, &damping, 1, 0, turn);
            AvatarModeRoam__YawSpring(self, dt, yaw, turnRate, timeConstant, damping);
        }
        break;
    }
    case AVATAR_YAW_SET: AvatarModeRoam__YawSet(self); break;
    case AVATAR_YAW_RATE: AvatarModeRoam__YawRate(self, dt); break;
    case AVATAR_YAW_RATE_ON_GROUND: AvatarModeRoam__YawRateOnGround(self, dt, yaw, groundTurnRate); break;
    case AVATAR_YAW_NO_RATE: AvatarModeRoam__YawNoRate(self); break;
    case AVATAR_YAW_FIXED: AvatarModeRoam__YawWithGround(self, yaw, groundTurnRate); break;
    }
    self->avatar->rot.SetRotY(self->avatar->yaw);
    Vec3f step;
    switch (self->speedMode) {
    case AVATAR_SPEED_FORWARD:
    case AVATAR_SPEED_WORLD:
    case AVATAR_SPEED_RELATIVE:
    case AVATAR_SPEED_COAST:
        if (self->speedMode != AVATAR_SPEED_COAST) {
            Vec3f dir;
            switch (self->speedMode) {
            case AVATAR_SPEED_FORWARD:
                dir = self->avatar->rot.Fwd();
                break;
            case AVATAR_SPEED_WORLD:
                dir.Set(sinf(self->moveYaw), 0.0f, cosf(self->moveYaw));
                break;
            case AVATAR_SPEED_RELATIVE: {
                float a = self->avatar->yaw + self->moveYaw;
                dir.Set(sinf(a), 0.0f, cosf(a));
                break;
            }
            }
            if (standing) {
                float timeConstant = AvatarRoamTuning__GetSpeedTimeConstant(&self->tuning, self->oldSurface);
                if (self->goalSpeed > 0.0f && timeConstant < 0.15f) {
                    F32 stickFriction, slideFriction;
                    AvatarRoamTuning__GetFriction(&self->tuning, self->oldSurface, &stickFriction, &slideFriction);
                    if (stickFriction > 5.0f) timeConstant = 0.15f;
                }
                AvatarModeRoam__PushOnGround(self, dt, &dir, &normal, &move, timeConstant);
            } else {
                Vec3f to;
                float a;
                if (speed < 0.75f) {
                    a = self->goalYaw;
                    to.Set(0.0f, 0.0f, 1.0f);
                    YawMatrix m(a);
                    to = to * m;
                    to = Unit(to);
                } else if (TurnsMoreThan(turn, 110.0f)) {
                    a = dir.y;      // always 0: the push points to +z
                    to.Set(0.0f, 0.0f, 1.0f);
                    YawMatrix m(a);
                    to = to * m;
                    to = Unit(to);
                } else {
                    to = dir;
                }
                AvatarModeRoam__PushInAir(self, dt, &to);
            }
        }
        if (standing) AvatarModeRoam__StepOnGround(self, dt, &normal, &move, &pos, &step);
        else AvatarModeRoam__StepInAir(self, &step, dt, self->tuning.air->SpeedTimeConstant);
        break;
    case AVATAR_SPEED_FALL: AvatarModeRoam__StepFall(self, &step, dt); break;
    case AVATAR_SPEED_FALL_WITH_GROUND: AvatarModeRoam__StepFallWithGround(self, dt, &pos, &groundVel, &step); break;
    case AVATAR_SPEED_STOP: AvatarModeRoam__StepStop(self, &step); break;
    case AVATAR_SPEED_WITH_GROUND: AvatarModeRoam__StepWithGround(self, &pos, &groundVel, &step); break;
    }
    Vec3f at = self->oldGroundPos;
    Vec3f left = step;              // what is left of the step
    if (standing) {
        if (self->oldGround) {
            Vec3f to = pos - self->oldGroundPos;
            float rise = Dot(normal, to) / normal.y;
            if (rise > 0.0f) at.y += rise;
        }
        left.y = (-(left.x * normal.x) - left.z * normal.z) / normal.y;
    }
    float bottom = self->oldGroundPos.Ref().y + step.y;
    if (self->footLiftChange > 0.0f) bottom += self->footLiftChange;
    float least = bottom - at.y;
    if (left.y < least) left.y = least;
    step.y += self->footLiftChange;
    Vec3f starts[3];
    Flat(Self(starts[1]), left.x, left.z);
    if (!Normalize(Self(starts[1]))) Self(starts[1]).Set(1.0f, 0.0f, 0.0f);
    Self(starts[1]) *= self->tuning.form->SurfaceSampleRadius;
    starts[1].y = self->tuning.form->StepHeight;
    starts[0].Set(starts[1].z, self->tuning.form->StepHeight, -starts[1].x);
    Self(starts[2]).Set(-starts[1].z, self->tuning.form->StepHeight, starts[1].x);
    int stopped = 0;
    CActor* ignored = 0;
    ActorInterface* other = self->state->GetIgnoredInterface();
    if (other) ignored = other->GetActor();
    gCollision->pool.Rewind();
    GroundHit best;
    GroundHit hit;
    CQueryLine q;
    q.includeMask = *(const Flags*)self->state->GetGroundLayers();
    q.excludeMask = kLayer0A000000;
    Ignore(q, ignored);
    q.GetRay().SetSides(kRayHitFront);
    q.GetRay().SetMode(kRayNearest);
    for (;;) {
        best.t = 1.1f;
        q.GetRay().dir = left;
        for (int k = 0; k < 3; k++) {
            q.GetRay().start = at + starts[k];
            gCollision->pool.Rewind();
            if (Cast(q, hit) && hit.normal.y > -0.9999f) best = hit;
        }
        if (best.t >= 1.0f) {
            Advance(at, left);
            break;
        }
        if (best.normal.y < self->maxSlopeCos) {
            // A wall: stop there and take away the velocity into it.
            TraceMovement("Hit Step");
            if (best.normal.y > 0.0f) {
                float up = self->tuning.form->StepHeight * best.normal.y;
                best.t += up / DotTemp(best.normal, left);
            }
            Advance(at, left * best.t);
            Vec3f wallVel;
            step.x *= best.t;
            step.z *= best.t;
            if (best.actor) AvatarModeRoam__GetActorVelocityAt(self, best.actor, &at, &wallVel);
            else ZeroVec(wallVel);
            float into = 1.0f / (1.0f - best.normal.y * best.normal.y);
            Vec3f away(into * best.normal.x, 0.0f, into * best.normal.z);
            into = (self->avatar->vel.x - wallVel.x) * best.normal.x + (self->avatar->vel.z - wallVel.z) * best.normal.z;
            if (into < 0.0f) {
                stopped = 1;
                self->avatar->vel.x -= into * away.x;
                Self(self->avatar->vel).z -= into * away.z;
            }
            if (self->oldGround) {
                Vec3f oldVel;
                AvatarModeRoam__GetActorVelocityAt(self, self->oldGround, &at, &oldVel);
                Retreat(wallVel, oldVel);
            }
            into = (self->push.x - wallVel.x) * best.normal.x + (Self(self->push).z - wallVel.z) * best.normal.z;
            if (into < 0.0f) {
                self->push.x -= into * away.x;
                Self(self->push).z -= into * away.z;
            }
            break;
        }
        // Ground that is not too steep: go there, and on along it with the rest of the step.
        TraceMovement("Hit Slope");
        float rest = 1.0f - best.t;
        Advance(at, left * best.t);
        at.y = (Dot(best.normal, best.pos) - at.x * best.normal.x - at.z * best.normal.z) / best.normal.y;
        left *= rest;
        left.y = (-(left.x * best.normal.x) - left.z * best.normal.z) / best.normal.y;
        least = bottom - at.y;
        if (left.y < least) left.y = least;
    }
    StopIgnoring(q);
    self->groundPos = self->oldGroundPos + step;
    int found = 0;
    if (AvatarModeRoam__FindGround(self, &at, self->tuning.form->StepHeight,
            Self(self->groundPos).y - at.y - self->oldHeightAboveGround - self->tuning.form->CollisionBuffer, &best))
        found = best.normal.y >= self->maxSlopeCos;
    Vec3f under, rel;               // velocity of the ground, and of the avatar relative to it
    float leaving;
    if (found) {
        float oldY = Self(self->groundPos).y;
        Self(self->groundPos).y = best.pos.y;
        float oldSpeed = Self(self->avatar->vel).y;
        if (best.actor != self->ground) {
            // The speed at the height of the ground instead of the end of the step.
            TraceMovement("Energy Adjust");
            Self(self->avatar->vel).y =
                oldSpeed * oldSpeed - 2.0f * self->avatar->tuning.Gravity * (Self(self->groundPos).y - oldY + self->footLift);
            if (Self(self->avatar->vel).y < 0.0f) Self(self->avatar->vel).y = 0.0f;
            else if (oldSpeed >= 0.0f) self->avatar->vel.y = sqrtf(Self(self->avatar->vel).y);
            else self->avatar->vel.y = -sqrtf(Self(self->avatar->vel).y);
        }
        AvatarModeRoam__SetGround(self, best.actor);
        if (self->ground) AvatarModeRoam__GetActorVelocityAt(self, self->ground, &self->groundPos, &under);
        else ZeroVec(under);
        rel = self->avatar->vel - under;
        leaving = Dot(best.normal, rel);
        float over;
        if (standing) over = leaving - AvatarRoamTuning__GetEscapeVelocity(&self->tuning, best.surface);
        else over = rel.y - 0.01f;
        if (over > 0.0f) {
            TraceMovement("Escape");
            self->heightAboveGround = 0.0f;
            found = 0;
            Self(self->groundPos).y = oldY;
            self->avatar->vel.y = oldSpeed;
            AvatarModeRoam__LeaveTrampoline(self);
            AvatarModeRoam__SetGround(self, 0);
        }
    } else {
        AvatarModeRoam__LeaveTrampoline(self);
        self->heightAboveGround = 0.0f;
        AvatarModeRoam__SetGround(self, 0);
    }
    if (found) {
        TraceMovement("Found Support");
        AvatarModeRoam__SetGroundPlane(self, &best);
        float vertical = rel.y - leaving / self->groundNormal.Ref().y;
        if (vertical <= 1e-5f || stopped) {
            self->avatar->vel.y = vertical + under.y;
        } else {
            int project = 1;
            if (self->wasOnGround) {
                float alt = rel.y - Dot(normal, rel) / normal.y;
                if (alt >= vertical) {
                    self->avatar->vel.y = vertical + under.y;
                    project = 0;
                } else if (alt > rel.y) {
                    SetY(rel, alt);
                    leaving = Dot(self->groundNormal, rel);
                    vertical = rel.y - leaving / Self(self->groundNormal).y;
                }
            }
            if (project) {
                Vec3f along(-rel.x * vertical, rel.x * rel.x + rel.z * rel.z, -rel.z * vertical);
                float den = Dot(along, self->groundNormal);
                if (!IsZero(den, leaving)) {
                    Retreat(rel, along * (leaving / den));
                    if (rel.y < -1e-5f) ZeroVec(rel);
                } else
                    ZeroVec(rel);
                self->avatar->vel = rel + under;
            }
        }
        self->onGround = 1;
        // The lowest corner of the body over the slope decides the height of its bottom.
        Vec3f slope = self->avatar->rot * self->groundNormal;
        Vec3f corner;
        SetY(corner, 0.0f);
        if (slope.x > 0.0f) corner.x = -self->avatar->tuning.extents->halfWidth;
        else corner.x = self->avatar->tuning.extents->halfWidth;
        if (slope.z > 0.0f) corner.z = self->avatar->tuning.extents->back;
        else corner.z = self->avatar->tuning.extents->front;
        corner = corner * self->avatar->rot + self->groundPos;
        self->groundHeight =
            Dot(self->groundNormal, best.pos - corner) / Self(self->groundNormal).y + self->tuning.form->StepHeight;
    } else {
        TraceMovement("No Support");
        self->onGround = 0;
        self->groundHeight = self->tuning.form->StepHeight;
    }
    self->groundHeight = CAvatar__RaiseBoundsMinY(self->avatar, self->groundHeight + self->footLift);
    if (IsLevel(LEVEL_D_VINE)) Self(self->groundPos).z = 0.0f;
    self->avatar->pos = self->groundPos;
    Self(self->avatar->pos).y -= self->footLift;
    self->contactRise = 0.0f;
}

#include "math/plain_calls_end.h"
