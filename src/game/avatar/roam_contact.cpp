// The roam mode of the avatar after a movement step: what the animation scripts are told, contacts with actors and walls, hits,
// surfaces that hurt, and the start of a jump.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/world.h"

// The name that the compiler gives the copy constructor.
__asm__(".set __20AvatarRoamTrampolineRC20AvatarRoamTrampoline,AvatarRoamTrampoline__CopyConstruct");

extern "C" {
extern S32 lbl_80407084;                    // 0, results of AvatarModeRoam__ResolveContact: nothing changed
extern S32 lbl_80407094;                    // 3, the avatar was moved
extern F32 lbl_80406F70;                    // pi / 2

void SetScriptVar(CAvatar* avatar, const char* name, int value, int thread) asm("CActor__SetAnimScriptVarInt");
int GetScriptVar(CAvatar* avatar, const char* name, int thread) asm("AvatarGetScriptVarInt");
void PushResult(CAvatar* avatar, int value, int thread) asm("AvatarPushInt");
void SendEvent(CEventDispatcher* events, int id, void* data, void* sender, EventHandler* to) asm("CEventDispatcher__Send");
int NeedsPushOut(CAvatar* avatar, CActor* other, Contact** contact, int test, F32* share) asm("CAvatar__NeedsPushOut");
int StopEffect(U32 handle) asm("Attacher__FreeById");
int AnimationFrame(AnimPlayer* player) asm("AnimPlayer__GetFrame");
int AttachEmitter(const char* emitter, CAvatar* avatar, char* bone, float a, float b) asm("Attacher__AttachEmitterToBone");
int SayLine(CAvatar* avatar, const char* line, float volume) asm("CAvatar__Say");
int IsHeld(AvatarInput* input, int button) asm("AvatarInput__IsHeld");
}

// Weapons with a hit of their own.
enum {
    kWeapon_1C = 0x1C,
    kWeaponMagicSphere = 0x35,
    kWeapon_37 = 0x37,
    kWeapon_66 = 0x66
};

static inline int IsSet(int x) { int r = 0; if (x) r = 1; return r; }
static inline int IsTrue(int x) { int r = 1; if (!x) r = 0; return r; }
static inline int Both(int a, int b) { return IsTrue(a) & IsTrue(b); }
static inline bool HasJuju(CAvatar* avatar, float cost)
{
    return AvatarInventory__GetAmount(avatar->inventory, AVATAR_ITEM_JUJU) >= cost;
}
static inline int HasGuise(AvatarInventory* inventory) { int r = 1; if (inventory->guise == AVATAR_ITEM_NONE) r = 0; return r; }
static inline void SetFloorHeight(CAvatar* avatar, float y) { F32 v = y; avatar->floorHeight->Set(&v); }
static inline void SetMount(CAvatar* avatar, CActor* actor) { GP(CActor) v = actor; avatar->mount->Set(&v); }
static inline bool HasLayer(CStageEntity* entity, const Flags& layer)
{
    bool r = true;
    if (!(entity->category.v & layer.v)) r = false;
    return r;
}
static inline bool IsDying(CActor* actor) { return actor->dying != 0 && actor->holdCount <= 0; }
static inline const char* ModelName(CActor* actor) { return actor->ts->info->name; }
static inline void Limit(float& v, float lo, float hi)
{
    if (!(v >= lo)) v = lo;
    else if (!(v <= hi)) v = hi;
}
static inline void CountDown(F32& timer, float dt) { timer -= dt; }
// `v = -v` takes another stack slot.
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
// Support of a box with the half extents `half` against a plane through p with the normal n, all in the space of the box.
static inline float BoxDepth(const Vec3f& half, const Vec3f& p, const Vec3f& n) { return -Dot(half, Abs(n).Ref()) - Dot(n, p); }
static inline float Depth(ObbShape* b, const Vec3f& p, const Vec3f& n)
{
    return BoxDepth(b->box.hi, ObbShape::Rows(p - *b->pos, *b->rot), ObbShape::Rows(n, *b->rot));
}
static inline void GetBounds(CAvatar* avatar, Vec3f& lo, Vec3f& hi)
{
    lo = avatar->center + avatar->box.box.lo;
    hi = avatar->center + avatar->box.box.hi;
}

extern "C" {
// End of a movement step: passes the new ground, speeds and juju state to the avatar and its animation scripts, and takes the
// juju that the movement costs.
void AvatarModeRoam__EndStep(AvatarModeRoam* self, float dt)
{
    AvatarSetScriptVarFloat(self->avatar, "previousLongitudinalSpeed", self->forwardSpeed, 0);
    self->forwardSpeed = (self->avatar->rot * self->push).Ref().z;
    if (!(self->forwardSpeed >= 0.0f)) self->forwardSpeed = 0.0f;
    self->avatar->isOnGround->Set(&self->onGround);
    if (self->onGround) SetFloorHeight(self->avatar, self->groundPos.y);
    S32 control;
    self->avatar->control->Get(&control);
    SetScriptVar(self->avatar, "onGround", IsSet(self->onGround), 0);
    SetScriptVar(self->avatar, "underControl", IsSet(control), 0);
    AvatarSetScriptVarFloat(self->avatar, "turnRate", self->avatar->angVel.y, 0);
    AvatarSetScriptVarFloat(self->avatar, "longitudinalSpeed", self->forwardSpeed, 0);
    AvatarSetScriptVarFloat(self->avatar, "verticalSpeed", self->avatar->vel.y, 0);
    AvatarSetScriptVarFloat(self->avatar, "previousVerticalSpeed", self->avatar->stepVel.y, 0);
    SetScriptVar(self->avatar, "jujuOn", Both(AvatarInventory__WantsPower(self->avatar->inventory),
        HasJuju(self->avatar, self->avatar->tuning.jujuMoveCostPerSecond)), 0);
    if (self->onGround && !self->wasOnGround && !(self->avatar->stepVel.y >= self->tuning.form->HardFallSpeed)) {
        if (!self->ground || !IsType(self->ground, kClass_Trampoline)) SetScriptVar(self->avatar, "trampSupport", 0, 0);
        else SetScriptVar(self->avatar, "trampSupport", 1, 0);
    }
    if (self->onGround && !self->wasOnGround) {
        if (self->ground && IsType(self->ground, kClass_Trampoline)) {
            self->avatar->tripFlags |= AVATAR_TRIP_TRAMPOLINE;
        } else {
            if (self->avatar->tripFlags & AVATAR_TRIP_TRAMPOLINE) {
                FollowCamera* camera = (FollowCamera*)CameraList__Find(&self->avatar->camera->stack, kFollowCam);
                // Read from a copy of the whole state.
                AvatarRoamTrampoline saved(((AvatarModeRoam*)self->avatar->modes[AVATAR_MODE_ROAM])->trampoline);
                FollowCamera__SetHeight(camera, 0, saved.savedCameraHeight);
            }
            self->avatar->tripFlags &= ~AVATAR_TRIP_TRAMPOLINE;
        }
    }
    AvatarModeRoam__UpdateHarmfulSurface(self);
    if (!self->wasOnGround || !self->onGround) {
        self->smoothVerticalSpeed = self->avatar->vel.y;
    } else {
        // The vertical speed on the ground, smoothed. A jump starts with it.
        float tau = self->tuning.JumpVelocityTimeConstant;
        float step = self->stepTime;
        float den = step + tau;
        float num = step * self->avatar->vel.y + tau * self->smoothVerticalSpeed;
        if (!IsZero(den, num)) self->smoothVerticalSpeed = num / den;
    }
    if (self->avatar->powerLevel > 0 && self->onGround && AvatarInventory__WantsPower(self->avatar->inventory) &&
        !(self->avatar->inventory->guise >= AVATAR_ITEM_BEAR && self->avatar->inventory->guise <= AVATAR_ITEM_BOAR)) {
        float share = self->goalSpeed / AvatarRoamTuning__GetMaxSpeed(&self->tuning, self->surface, self->onGround);
        AvatarInventory__PayJuju(self->avatar->inventory, 0, self->avatar->tuning.jujuMoveCostPerSecond * self->stepTime * share);
    }
}

// After all steps of a frame: notes a landing or the loss of the ground, plays the landing sound of the surface, and runs the
// mid-air dash, which ends with its time or when the jump button is released.
void AvatarModeRoam__AfterSteps(AvatarModeRoam* self)
{
    if (self->onGroundLastFrame == self->onGround) {
        self->landed = 0;
        self->leftGround = 0;
    } else if (self->onGround) {
        self->landed = 1;
        self->leftGround = 0;
    } else {
        self->landed = 0;
        self->leftGround = 1;
    }
    self->jumpStarted = 0;
    self->jumpTurnDue = 0;
    self->state->moving = 0;
    if (self->landed) {
        float volume = -self->avatar->stepVel.y;
        if (!(volume <= 2.0f)) {
            volume = volume * 0.1f + 0.2f;
            Limit(volume, 0.0f, 1.0f);
            AvatarModeRoam__PlayLandSound(self, AvatarRoamTuning__GetFootEffect(&self->tuning, self->surface), volume);
        }
    }
    self->state->moving = 0;
    if (self->midAirDashing) {
        float dt = gTime.dt;
        self->midAirDashTime -= dt;
        if (AvatarInventory__WantsPower(self->avatar->inventory))
            AvatarInventory__PayJuju(self->avatar->inventory, 0, self->avatar->tuning.jujuMidAirDashCost * dt);
        if (!IsHeld(self->avatar->input, AVATAR_INPUT_A) || !(self->midAirDashTime >= 0.0f)) {
            self->midAirDashing = 0;
            self->fallDrag = 0.0f;
        }
    }
    if (!HasGuise(self->avatar->inventory)) SetScriptVar(self->avatar, "bIsMidAirDashing", self->midAirDashing, 0);
}
}

// The puffs of boom dust burn on in every state.
void AvatarModeRoam::Update(F32 dt) { AvatarRoamBoomDust__UpdatePuffs(&carry, dt); }

extern "C" {
// Shape tree against another entity: the box of the avatar, but in the air the ground probe for entities on the no-ground layer.
CollisionInterface* AvatarModeRoam__GetCollision(AvatarModeRoam* self, CStageEntity* other)
{
    if (!self->onGround && HasLayer(other, kLayer02000000)) return &self->probe;
    ActorInterface& body = *self->avatar;
    return &body;
}

// Moves the point `local` of the box to the face across axis `c` (row r) on the side of the camera; `normal` gets the normal of
// that face.
#define SNAP_TO_FACE(c, r) \
    if (!(cameraLocal.c < 0.0f)) { local.c = boxHi.c; normal = b->rot->Row(r); } \
    else { local.c = boxLo.c; normal = -b->rot->Row(r); }

// Pushes the avatar out of its contact with other, cancels the velocity into it and looks for the ground again. The result is
// lbl_80407094 when it moved by more than 0.01, else lbl_80407084.
int AvatarModeRoam__ResolveContact(AvatarModeRoam* self, CActor* other, Contact* contact, int test)
{
    F32 share;
    Vec3f point, normal;
    if (!NeedsPushOut(self->avatar, other, &contact, test, &share) || !Contact__GetPlane(contact, &point, &normal))
        return lbl_80407084;
    if (self->avatar == contact->b) Flip(normal);
    int alongGround = 0;
    float d;
    if (self->onGround && !self->steep) {
        d = Dot(self->groundNormal, normal);
        if (d < 0.95f) {
            alongGround = 1;
            if (d < -0.95f && IsType(other, kClass_Actor)) {
                // Pressed against the ground from above: leave the box of the actor by a side instead.
                if (other->collision) {
                    ObbShape* b = (ObbShape*)((ActorInterface*)(CollisionInterface*)other->collision)->ActorInterface_v14();
                    const Vec3f& boxHi = b->box.hi;
                    const Vec3f& boxLo = b->box.lo;
                    Vec3f facing = Abs(ObbShape::Rows(normal, *b->rot));
                    Vec3f local = ObbShape::Rows(point - *b->pos, *b->rot);
                    Vec3f inside = b->box.hi - Abs(local);
                    Vec3f cameraLocal = ObbShape::Rows(self->avatar->camera->pos - *b->pos, *b->rot);
                    if (facing.x > facing.y) {
                        if (facing.x > facing.z) {
                            if (inside.y < inside.z) { SNAP_TO_FACE(y, 1) } else { SNAP_TO_FACE(z, 2) }
                        } else {
                            if (inside.y < inside.x) { SNAP_TO_FACE(y, 1) } else { SNAP_TO_FACE(x, 0) }
                        }
                    } else {
                        if (facing.y > facing.z) {
                            if (inside.x < inside.z) { SNAP_TO_FACE(x, 0) } else { SNAP_TO_FACE(z, 2) }
                        } else {
                            if (inside.y < inside.x) { SNAP_TO_FACE(y, 1) } else { SNAP_TO_FACE(x, 0) }
                        }
                    }
                    point = local * *b->rot + *b->pos;
                    d = Dot(self->groundNormal, normal);
                }
            }
        }
    }
    F32 depthA, depthB;
    if (self->avatar == contact->b) Contact__GetDepths(contact, &point, &normal, &depthA, &depthB);
    else Contact__GetDepths(contact, &point, &normal, &depthB, &depthA);
    Vec3f move;
    if (alongGround) {
        float e = 0.001f;
        if (!(share < 0.0f)) e -= share * depthB;
        else e -= share * depthA;
        point += normal * e;
        ActorInterface& body = *self->avatar;
        float depth = Depth((ObbShape*)(&body)->ActorInterface_v14(), point, normal);
        if (!(depth < 0.0f)) {
            ZeroVec(move);
        } else {
            float k = depth / (d * d - 1.0f);
            move = (normal - self->groundNormal * d) * k;
        }
    } else {
        float e = 0.001f;
        if (!(share < 0.0f)) e = (1.0f - share) * depthB + e;
        else e = (depthB - share * depthA) + e;
        move = normal * e;
    }
    // The body gives way first, down to its smallest box.
    move = ObbShape::Rows(move, self->avatar->rot);
    Vec3f lo, hi;
    GetBounds(self->avatar, lo, hi);
    if (move.x > 0.0f) { float x = lo.x + move.x; move.x = x - CAvatar__SetBoundsMinX(self->avatar, x); }
    else { float x = hi.x + move.x; move.x = x - CAvatar__SetBoundsMaxX(self->avatar, x); }
    if (move.z > 0.0f) { float z = lo.z + move.z; move.z = z - CAvatar__SetBoundsMinZ(self->avatar, z); }
    else { float z = hi.z + move.z; move.z = z - CAvatar__SetBoundsMaxZ(self->avatar, z); }
    move = move * self->avatar->rot;
    if (self->onGround) self->contactRise += Dot(move, self->groundNormal) / Y(self->groundNormal);
    self->groundPos += move;
    self->avatar->pos = self->groundPos;
    Self(self->avatar->pos).y -= self->footLift;
    self->avatar->Actor_v17();
    Vec3f otherVel;
    if (IsType(other, kClass_Protagonist)) {
        otherVel = ((ActorInterface*)(CollisionInterface*)other->collision)->ActorInterface_v08(point);
        Vec3f a = Abs(otherVel);
        if (a.x > 10000.0f || a.y > 10000.0f || a.z > 10000.0f) ZeroVec(otherVel);
    } else {
        ZeroVec(otherVel);
    }
    {
        float into = Dot(normal, self->avatar->vel - otherVel);
        if (into < 0.0f) self->avatar->vel -= normal * (into * 0.6f);
    }
    if (self->ground) {
        Vec3f groundVel;
        AvatarModeRoam__GetActorVelocityAt(self, self->ground, &point, &groundVel);
        otherVel -= groundVel;
    }
    {
        float into = Dot(normal, self->push - otherVel);
        if (into < 0.0f) self->push -= normal * into;
    }
    RayHit hit;
    Vec3f& pos = self->groundPos;
    if (self->contactRise < 0.0f) self->contactRise = 0.0f;
    if (AvatarModeRoam__FindGround(self, &self->avatar->pos, self->groundHeight + self->tuning.form->CollisionBuffer,
            self->footLift - self->heightAboveGround - self->contactRise - self->tuning.form->CollisionBuffer, &hit) &&
        !(hit.normal.y < 1e-6f)) {
        float y = pos.y;
        pos.y = hit.pos.y;
        AvatarModeRoam__SetGround(self, hit.actor);
        Vec3f groundVel;
        if (self->ground) AvatarModeRoam__GetActorVelocityAt(self, self->ground, &self->groundPos, &groundVel);
        else ZeroVec(groundVel);
        Vec3f vel = self->avatar->vel - groundVel;
        float vn = Dot(hit.normal, vel);
        float rise;
        if (self->onGround) rise = vn - AvatarRoamTuning__GetEscapeVelocity(&self->tuning, hit.surface);
        else rise = vel.y;
        if (!(rise > 0.0f) || self->onGround) {
            AvatarModeRoam__SetGroundPlane(self, &hit);
            float up = vel.y - vn / Y(self->groundNormal);
            if (!(up > 1e-5f)) {
                self->avatar->vel.y = up + groundVel.y;
            } else {
                Vec3f downhill(-vel.x * up, vel.x * vel.x + vel.z * vel.z, -vel.z * up);
                float den = Dot(downhill, self->groundNormal);
                if (IsZero(den, vn)) {
                    ZeroVec(vel);
                } else {
                    vel -= downhill * (vn / den);
                    if (vel.y < -1e-5f) ZeroVec(vel);
                }
                self->avatar->vel = vel + groundVel;
            }
            self->onGround = 1;
            self->avatar->pos = self->groundPos;
            Self(self->avatar->pos).y -= self->footLift;
        } else {
            pos.y = y;
            AvatarModeRoam__SetGround(self, 0);
            self->heightAboveGround = 0.0f;
            self->onGround = 0;
        }
    } else {
        if (normal.y > 0.8f) {
            // On top of something that is no ground: slide off.
            Vec3f dir;
            Vec3f away = self->avatar->pos - point;
            const Vec3f& vel = self->avatar->vel;
            if (!(__builtin_fabsf(vel.x) < 1e-7f) || !(__builtin_fabsf(vel.z) < 1e-7f)) dir = vel;
            else if (!(__builtin_fabsf(away.x) < 1e-7f) || !(__builtin_fabsf(away.z) < 1e-7f)) dir = away;
            else dir.Set(1.0f, 0.0f, 0.0f);
            SetY(dir, 0.0f);
            NormFast(dir);
            self->avatar->vel += dir * 2.0f;
            Self(self->avatar->vel).y -= 2.0f;
        }
        AvatarModeRoam__SetGround(self, 0);
        self->onGround = 0;
        self->heightAboveGround = 0.0f;
    }
    int result = lbl_80407094;
    if (!(Dot(move, move) > 1e-4f)) result = lbl_80407084;
    return result;
}

// The avatar touches an actor: creatures and catapults get event 0x14, and what can be ridden becomes the mount. The texts are
// made for a debug output that is gone.
void AvatarModeRoam__Touch(AvatarModeRoam* self, CActor* other, Contact* contact)
{
    if (other->category.Only(kLayer00000004).v == 0) SetScriptVar(self->avatar, "rollHitWall", 1, 0);
    if (!IsType(other, kClass_Actor)) return;
    if (IsDying(other)) {
        char text[0x100];
        sprintf(text, "Reject %s who is dying", ModelName(other));
        return;
    }
    if (IsType(other, kClass_Simple)) {
        SendEvent(&gEvents, EVENT_TO_ACTORS | 0x14, self->avatar, self, (CSimple*)other);
        if (IsType(other, kClass_Mover)) SetMount(self->avatar, other);
    } else if (IsType(other, kClass_Catapult)) {
        SendEvent(&gEvents, EVENT_TO_ACTORS | 0x14, self->avatar, self, (CCatapult*)other);
        SetMount(self->avatar, other);
    }
    char text[0x100];
    sprintf(text, "Accept %s", ModelName(other));
}

// Treats the avatar as standing, on nothing in particular.
void AvatarModeRoam__ForceOnGround(AvatarModeRoam* self, int arg)
{
    AvatarModeRoam__SetGround(self, 0);
    self->onGround = 1;
}

// Hit by a magic sphere: the head grows to 1.5, 2 and 3 times its size, and the third hit kills.
void AvatarModeRoam__HitByMagicSphere(AvatarModeRoam* self)
{
    CEventDispatcher__SendToAll(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | 0x9D, 0, self->avatar);
    if (self->avatar->chains) {
        BoneChainSet__SetExternalForceScale(self->avatar->chains, 1.0f);
        BoneChainSet__DeactivateAll(self->avatar->chains);
    }
    Sfx__Play3DAtPos("sphere_miss", &self->avatar->pos, 0);
    CAvatar* avatar = self->avatar;
    float scale = avatar->headScaleRest;
    float e = 1e-7f;
    if (__builtin_fabsf(scale - 1.0f) < e) {
        avatar->headScaleRest = 1.5f;
    } else if (__builtin_fabsf(scale - 1.5f) < e) {
        avatar->headScaleRest = 2.0f;
    } else if (__builtin_fabsf(scale - 2.0f) < e) {
        float change = -500.0f;
        avatar->headScaleRest = 3.0f;
        CAvatar__AdjustHealth(self->avatar, change);
    }
}
// Yaw of math/geom.h in one function: the nested one gives other registers.
static inline float Heading(const Vec3f& v)
{
    float x = v.x, z = v.z;
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
// WrapPiN on the variable itself: the inline function gives other registers.
#define WRAP_ANGLE(a) \
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f; \
    while (a < -lbl_80406F68) a += lbl_80406F6C; \
    while (a > lbl_80406F68) a -= lbl_80406F6C;

// The avatar is hit from `dir` and loses health. A speed above 5 throws it back into the wall splat state, a weaker hit only
// starts the hit animation.
void AvatarModeRoam__Hit(AvatarModeRoam* self, const Vec3f* pos, const Vec3f* dir, float speed, float damage, int kind, int a,
    int b)
{
    // The state may take the hit itself; it gets the same arguments.
    if (self->state->AvatarState_v24((int)pos, (int)dir, kind, a, speed, damage, (U32*)b) != 0) return;
    if (AvatarModeRoam__GetStateId(self) == AVATAR_ROAM_SHEEP) return;
    if (AvatarModeRoam__GetStateId(self) == AVATAR_ROAM_CARRY) AvatarRoamBoomDust__BreakBarrel(&self->carry);
    if (AvatarModeRoam__GetStateId(self) == AVATAR_ROAM_FLEA) {
        if (self->flea.step > 1) return;
        AvatarModeRoam__StartStandard(self);
    }
    if (Avatar__GetThwarkState(self->avatar) != 0) Avatar__SetThwarkState(self->avatar, 0);
    if (U32 emitter = GetScriptVar(self->avatar, "thwarkChargeEmitterHandle", 0)) {
        StopEffect(emitter);
        SetScriptVar(self->avatar, "thwarkChargeEmitterHandle", 0, 0);
    }
    if (self->avatar->healthState > 2) return;
    if (self->avatar->ts->threads[TS_THREAD_ANIM]->label == AVATAR_ANIM_RESPAWNED) return;
    if (kind == kWeaponMagicSphere) {
        AvatarModeRoam__HitByMagicSphere(self);
        return;
    }
    damage = -damage;
    if (kind == kWeapon_66) CEventDispatcher__SendToAll(&gEvents, EVENT_TO_ACTORS | 0xDB, (void*)(int)damage, self);
    CAvatar__AdjustHealth(self->avatar, damage);
    self->avatar->invulnerableTime = 0.5f;
    Vec3f v = -*dir;
    v *= speed;
    Vec3f& back = v;
    if (self->onGround != 0) {
        if (kind == kWeapon_1C || kind == kWeapon_37) back.y = 0.0f;
        else back.y = Max(back.y, speed * 0.3f);
    }
    int turned = 0;
    if (speed > 5.0f) {
        self->avatar->vel += v;
        // Faces along the flight, or against it if that is nearer.
        float yaw = Heading(v);
        float difference = self->avatar->yaw - yaw;
        WRAP_ANGLE(difference)
        if (fabsf(difference) > lbl_80406F70) {
            yaw = yaw + lbl_80406F68;
            WRAP_ANGLE(yaw)
            turned = 1;
        }
        self->avatar->yaw = yaw;
    }
    PlayHitVoiceOver(self->avatar);
    if (speed > 5.0f) {
        if (AvatarModeRoam__GetStateId(self) != AVATAR_ROAM_WALL_SPLAT) {
            AvatarModeRoam__StartWallSplat(self);
            self->thrown = 1;
            self->thrownForward = turned ^ 1;
        }
    } else {
        if (AvatarModeRoam__GetStateId(self) == AVATAR_ROAM_WALL_SPLAT) AvatarModeRoam__StartStandard(self);
        if (AvatarModeRoam__IsAttackAnimation(self) == 0) CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_HIT, 0, 0, 0, 1);
    }
}

// Does an attack animation run that a hit does not interrupt?
int AvatarModeRoam__IsAttackAnimation(AvatarModeRoam* self)
{
    short animation = ts_GetCurrentScript(self->avatar->ts, TS_THREAD_ANIM);
    if ((animation >= AVATAR_ANIM_SWING_UP && animation <= AVATAR_ANIM_LIGHTNING_2) ||
        animation == AVATAR_ANIM_CHARGED_SWING_JUJU_A || animation == AVATAR_ANIM_CHARGED_SWING_JUJU_B ||
        animation == AVATAR_ANIM_CHARGED_SWING_B || animation == AVATAR_ANIM_CHARGED_SWING_A ||
        animation == AVATAR_ANIM_3F01 || animation == AVATAR_ANIM_3F00 || animation == AVATAR_ANIM_JUMP_ROLL_JUJU ||
        animation == AVATAR_ANIM_KUNG_LAO || animation == AVATAR_ANIM_SWING_1 || animation == AVATAR_ANIM_SWING_2) return 1;
    return 0;
}

// Surfaces that hurt: a hot one takes 1 health per second (0.05 from the boar), lava 10 and sets the feet on fire, an ice slide
// 0.33 if the avatar has no guise.
void AvatarModeRoam__UpdateHarmfulSurface(AvatarModeRoam* self)
{
    if (!gTime.mode) return;
    int previous = self->harmfulSurface;
    if (self->onGround) {
        if (self->surface != previous) {
            self->harmfulSurface = self->surface;
            self->harmfulSurfaceTime = 0.0f;
        }
        CountDown(self->harmfulSurfaceTime, gTime.dt);
        if (!(self->harmfulSurfaceTime > 0.0f)) {
            if (self->harmfulSurface == (S32)gWorld->surfaceHot) {
                if (self->avatar->healthState <= 2) {
                    if (gWorld->napalm) {
                        Vec3f pos(self->avatar->pos);
                        if (NapalmManager__IsInPuddle(gWorld->napalm, &pos) == 1) goto out;
                    }
                    if (self->avatar->ts->threads[TS_THREAD_ANIM]->label != AVATAR_ANIM_JUMP &&
                        self->avatar->ts->threads[TS_THREAD_ANIM]->label != AVATAR_ANIM_IN_AIR) {
                        float seconds;
                        if (self->avatar->inventory->guise == AVATAR_ITEM_BOAR) {
                            seconds = 20.0f;
                            if (AnimationFrame(&self->avatar->ts->players[0]) == 8) SayLine(self->avatar, "hit_grunt", 1.0f);
                        } else {
                            CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_HOT_FOOT, 0, 1, 0, 1);
                            seconds = 1.0f;
                        }
                        CAvatar__AdjustHealth(self->avatar, -1.0f / seconds * gTime.dt);
                        if (self->avatar->hotFootEffects[0]) Attacher__SetEnabled(self->avatar->hotFootEffects[0], 1);
                        if (self->avatar->hotFootEffects[1]) Attacher__SetEnabled(self->avatar->hotFootEffects[1], 1);
                    }
                }
            } else if (self->harmfulSurface == (S32)gWorld->surfaceLava) {
                if (self->avatar->healthState <= 2) {
                    CAvatar__AdjustHealth(self->avatar, gTime.dt * -10.0f);
                    AvatarModeRoam__StartFootFire(self);
                    SayLine(self->avatar, "hit_grunt", 1.0f);
                }
            } else if (self->harmfulSurface == (S32)gWorld->surfaceIceSlide) {
                if (self->avatar->healthState <= 2 && !HasGuise(self->avatar->inventory)) {
                    CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_HOT_FOOT, 0, 1, 0, 1);
                    CAvatar__AdjustHealth(self->avatar, gTime.dt * -0.33333334f);
                }
            } else {
                self->harmfulSurfaceTime = 3.39e38f;    // harmless, not tested again
            }
        }
    } else {
        self->harmfulSurface = -1;
    }
out:
    if (self->harmfulSurface != previous) {
        if (previous == (S32)gWorld->surfaceHot) {
            if (self->avatar->hotFootEffects[0]) Attacher__SetEnabled(self->avatar->hotFootEffects[0], 0);
            if (self->avatar->hotFootEffects[1]) Attacher__SetEnabled(self->avatar->hotFootEffects[1], 0);
        } else if (previous == (S32)gWorld->surfaceLava) {
            AvatarModeRoam__StopFootFire(self);
        }
    }
}

// Sets both feet on fire.
void AvatarModeRoam__StartFootFire(AvatarModeRoam* self)
{
    char* bone = CActor__GetBoneByName(self->avatar, "bigf!1");
    if (bone && !self->footFireEffects[0])
        self->footFireEffects[0] = AttachEmitter("BM_Mummy_Fire_Small", self->avatar, bone, 0.0f, 0.0f);
    bone = CActor__GetBoneByName(self->avatar, "bigf!3");
    if (bone && !self->footFireEffects[1])
        self->footFireEffects[1] = AttachEmitter("BM_Mummy_Fire_Small", self->avatar, bone, 0.0f, 0.0f);
}

// Puts out the fire on the feet.
void AvatarModeRoam__StopFootFire(AvatarModeRoam* self)
{
    for (unsigned i = 0; i <= 1; i++) {
        if (self->footFireEffects[i]) {
            StopEffect(self->footFireEffects[i]);
            self->footFireEffects[i] = 0;
        }
    }
}

// Called by the jump animation with its time: while the jump button is held, each of the JumpHeights parts of JumpMaxInputTime
// adds JumpIntervalBoost to the speed.
void VariableHeightJump(AvatarModeRoam* self, int thread)
{
    AvatarRoamForm* form = self->tuning.form;
    float boost = form->JumpIntervalBoost;
    float maxTime = form->JumpMaxInputTime;
    float heights = form->JumpHeights;
    float time = ts_PopFloat(self->avatar->ts, thread);
    if (!(__builtin_fabsf(time) >= 1e-7f)) self->lastBoostTime = time;
    CAvatar* avatar = self->avatar;
    float interval = maxTime / heights;
    float elapsed = time - self->lastBoostTime;
    if (avatar->healthState > 2) return;
    if (self->doubleJumping) return;
    if (self->midAirDashing) return;
    if (avatar->ts->threads[TS_THREAD_ANIM]->label != AVATAR_ANIM_JUMP) return;
    if (!IsHeld(avatar->input, AVATAR_INPUT_A)) return;
    if (elapsed <= interval) return;
    if (self->lastBoostTime > maxTime) return;
    AddY(self->avatar->vel, boost);
    self->lastBoostTime = time;
}

// Starts a jump and tells the script whether it did (1 or 0). The speed depends on the surface; a second jump in the air has the
// speed of the form, or the stronger one after a trampoline. There is no jump from a vertical face.
void JumpLaunch(AvatarModeRoam* self)
{
    if (self->avatar->healthState <= 2) {
        self->avatar->vel.y = self->smoothVerticalSpeed;
        self->midAirDashing = 0;
        self->fallDrag = 0.0f;
        float cost = 0.0f;
        int anim = self->avatar->ts->threads[TS_THREAD_ANIM]->label;
        float speed = AvatarRoamTuning__GetInitialJumpThrust(&self->tuning, self->surface);
        if (anim == AVATAR_ANIM_700 || anim == AVATAR_ANIM_701 || anim == AVATAR_ANIM_JUMP_303) {
            speed *= 1.43f;
        } else if (!self->onGround && self->doubleJumping) {
            if (!(self->avatar->tripFlags & AVATAR_TRIP_TRAMPOLINE)) {
                cost = self->avatar->tuning.jujuDoubleJumpCost;
                speed = self->tuning.form->DoubleJumpDeltaSpeed;
            } else {
                speed *= 1.43f;
            }
        } else {
            cost = self->avatar->tuning.jujuJumpCost;
        }
        if (AvatarInventory__WantsPower(self->avatar->inventory)) {
            if (!(AvatarInventory__GetAmount(self->avatar->inventory, AVATAR_ITEM_JUJU) < cost))
                AvatarInventory__PayJuju(self->avatar->inventory, 0, cost);
        }
        float c = self->groundNormal.y;
        if (!(c <= 1.0f)) c = 1.0f;
        float s = sqrtf(1.0f - c * c);
        if (IsZero(c, s)) {
            PushResult(self->avatar, 0, 0);
            return;
        }
        F32 stickFriction, slideFriction;   // not used
        AvatarRoamTuning__GetFriction(&self->tuning, self->surface, &stickFriction, &slideFriction);
        self->avatar->vel.y = speed;
        PushResult(self->avatar, 1, 0);
        AvatarModeRoam__SetGround(self, 0);
        self->onGround = 0;
        self->heightAboveGround = 0.0f;
        self->jumpStarted = 1;
        self->jumpTurnDue = 1;
    } else {
        PushResult(self->avatar, 0, 0);
    }
    self->timeInAir = 0.0f;
}
}
