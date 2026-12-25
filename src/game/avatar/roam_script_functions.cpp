// Functions and event handlers of the roam mode that the animation scripts of the avatar call: mid-air dash, footsteps, effects of the
// ground, speeds and the direction in which a fallen avatar lies.
#define OWNS_80138EC8
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/animation.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/effect.h"
#include "game/offset.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/world.h"

extern "C" {
// Tables by avatar surface type, the result of AvatarRoamTuning__GetFootEffect.
extern S32 lbl_803A2D90[21];                // not zero: footprints stay on it
extern GP(const char) lbl_803A2DE4[21];     // step effects, walking: the foot that touched down
extern GP(const char) lbl_803A2E38[21];     // the other foot
extern GP(const char) lbl_803A2E8C[21];     // step effects, running: the foot that touched down
extern GP(const char) lbl_803A2EE0[21];     // the other foot
extern GP(const char) lbl_803A3030[21];     // roll effects
extern GP(const char) lbl_803A3084[21];     // landing effects
extern GP(const char) lbl_803A30D8[21];     // slide effects
extern F32 lbl_80406F8C;                    // 180 / pi

void AvatarModeRoam__StepOnNapalm(AvatarModeRoam* self, Vec3f* pos);
void AvatarModeRoam__SetGround(AvatarModeRoam* self, CActor* ground);
void AvatarModeRoam__PlayStepSound(AvatarModeRoam* self, int surface);

Vec3f BoneStart(CActor* actor, int bone) asm("CActor__GetBoneStartModelPos");            // model space
Vec3f BoneEnd(CActor* actor, int bone) asm("CActor__GetBoneEndModelPos");              // model space
Vec3f BoneWorldPosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
}

// Feet in the arguments of the scripts.
enum {
    kLeftFoot = 1,
    kRightFoot = 2
};

static inline int SurfaceType(AvatarModeRoam* self) { return AvatarRoamTuning__GetFootEffect((char*)&self->tuning, self->surface); }
static inline void PushResult(CAvatar* avatar, int value, int thread) { AvatarPushInt((char*)avatar, value, thread); }
static inline int PopInt(CAvatar* avatar, int thread) { return AvatarPopInt((char*)avatar, thread); }
static inline void SpawnEffect(const char* name, Vec3f* pos, float scale)
{
    ParticleEffect__Spawn(name, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, scale, 0, -1, 0, 0);
}

extern "C" {
// Starts the dash in the air. Pushes 0 if the avatar is dead or on the ground, else 1.
void MidAirDashLaunch(AvatarModeRoam* self)
{
    if (self->avatar->healthState <= 2 && !self->onGround) {
        self->unk_2800 = self->unk_295C;
        self->avatar->vel.y = self->unk_28E8;
        self->swinging = 1;
        if (self->jumps <= 1) {
            self->swingTime = self->tuning.form->MidAirDashTimeOut;
            Vec3f local(0.0f, self->tuning.form->MidAirDashDeltaYSpeed, self->tuning.form->MidAirDashDeltaZSpeed);
            Vec3f delta = local * self->avatar->rot;
            self->avatar->vel.y = delta.y;
            SetY(delta, 0.0f);
            self->avatar->vel += delta;
        }
        AvatarModeRoam__SetGround(self, 0);
        self->unk_2830 = 0.0f;
        self->unk_28C8 = 1;
        self->unk_28CC = 1;
        PushResult(self->avatar, 1, 0);
        Sfx__Play3D("Tak_glide", self->avatar, 1.0f, 0.0f, 0);
    } else {
        PushResult(self->avatar, 0, 0);
    }
}

// Pops the foot, the frame in which it touches down and the current frame. The condition of the script becomes 1 if the current frame is
// one of the three that begin there, and this foot was not the last one that made a footprint.
void TestFootprint(AvatarModeRoam* self)
{
    int foot = PopInt(self->avatar, 0);
    int first = PopInt(self->avatar, 0);
    int frame = PopInt(self->avatar, 0);
    ts_Actor* ts = self->avatar->ts;
    if (!ts->players[0].current || (self->unk_2958 & foot)) {
        ts->threads[TS_THREAD_ANIM]->condition = 0;
        return;
    }
    int length = Animation__GetFrameCount(ts->players[0].current);
    int end = (first + 3) % length;
    if (end < first ? ((frame >= 0 && frame < end) || (frame >= first && frame < length)) : (frame >= first && frame < end)) {
        self->unk_2958 = foot;
        self->avatar->ts->threads[TS_THREAD_ANIM]->condition = 1;
    } else {
        self->avatar->ts->threads[TS_THREAD_ANIM]->condition = 0;
    }
}

// Pops the feet that touch down: sound, footprint and particles of the step. Moving platforms take no footprints.
void Footprint(AvatarModeRoam* self)
{
    int feet = PopInt(self->avatar, 0);
    if (!self->onGround && self->airborne) return;
    int surface = SurfaceType(self);
    AvatarModeRoam__PlayStepSound(self, surface);
    Vec3f left = BoneWorldPosition(self->avatar, self->avatar->leftFootBone);
    SetY(left, self->avatar->CActor::pos.y + 0.05f);
    Vec3f right = BoneWorldPosition(self->avatar, self->avatar->rightFootBone);
    right.y = self->avatar->CActor::pos.y + 0.05f;
    if (lbl_803A2D90[surface]) {
        int allowed = 1;
        if (self->ground && IsType(self->ground, kClass_Simple)) {
            switch (((CSimple*)(CActor*)self->ground)->actorType) {
            case ACTOR_FLOATER:
            case ACTOR_MOVER:
            case ACTOR_SUSPENSION_BRIDGE:
            case ACTOR_TEETER:
            case ACTOR_TRAMPOLINE:
            case ACTOR_PRESSURE_PLATE:
            case ACTOR_RISER_PLATFORM:
                allowed = 0;
                break;
            }
        }
        if (allowed) {
            if (feet & kLeftFoot) {
                ((GroundDecalSet*)(char*)self->avatar->footprints)->model = self->avatar->leftFootprint;
                GroundDecalSet__AddOnGround(self->avatar->footprints, &left, self->avatar->yaw * lbl_80406F8C);
            }
            if (feet & kRightFoot) {
                ((GroundDecalSet*)(char*)self->avatar->footprints)->model = self->avatar->rightFootprint;
                GroundDecalSet__AddOnGround(self->avatar->footprints, &right, self->avatar->yaw * lbl_80406F8C);
            }
        }
    }
    if (feet & kLeftFoot) {
        Vec3f pos = left;
        AvatarModeRoam__StepOnNapalm(self, &pos);
    }
    if (feet & kRightFoot) {
        Vec3f pos = right;
        AvatarModeRoam__StepOnNapalm(self, &pos);
    }
    const char* stepping;
    const char* other;
    if (LenSq(self->avatar->vel) > 9.0f) {
        stepping = lbl_803A2E8C[surface];
        other = lbl_803A2EE0[surface];
    } else {
        stepping = lbl_803A2DE4[surface];
        other = lbl_803A2E38[surface];
    }
    const char* leftEffect = 0;
    const char* rightEffect = 0;
    switch (feet) {
    case kLeftFoot:
        leftEffect = stepping;
        rightEffect = other;
        break;
    case kRightFoot:
        leftEffect = other;
        rightEffect = stepping;
        break;
    case kLeftFoot | kRightFoot:
        rightEffect = stepping;
        leftEffect = stepping;
        break;
    }
    ParticleEffect__Spawn(leftEffect, &left, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, self->avatar->light.intensity, 0, -1, 0, 0);
    ParticleEffect__Spawn(rightEffect, &right, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, self->avatar->light.intensity, 0, -1, 0, 0);
}

void RollParticle(AvatarModeRoam* self)
{
    int surface = SurfaceType(self);
    CAvatar* avatar = self->avatar;
    const char* effect = lbl_803A3030[surface];
    Vec3f pos = avatar->CActor::pos;
    if (effect) SpawnEffect(effect, &pos, avatar->light.intensity);
}

void LandParticle(AvatarModeRoam* self)
{
    Vec3f pos = self->avatar->CActor::pos;
    AddY(pos, 0.25f);
    int surface = SurfaceType(self);
    const char* effect = lbl_803A3084[surface];
    if (effect) SpawnEffect(effect, &pos, self->avatar->light.intensity);
}

void SlideParticle(AvatarModeRoam* self)
{
    int surface = SurfaceType(self);
    CAvatar* avatar = self->avatar;
    const char* effect = lbl_803A30D8[surface];
    Vec3f pos = avatar->CActor::pos;
    if (effect) SpawnEffect(effect, &pos, avatar->light.intensity);
}

// Tells the napalm of the level where a foot touched down.
void AvatarModeRoam__StepOnNapalm(AvatarModeRoam* self, Vec3f* pos)
{
    CWorld* world = gWorld;
    if (world->napalm) {
        Vec3f point = *pos;
        NapalmManager__StepAt((char*)(NapalmManager*)world->napalm, &point);
    }
}

// Lets the avatar stumble if bit 0 of its trip flags is set, and clears the bit.
void HitTripWire(AvatarModeRoam* self)
{
    CAvatar* avatar = self->avatar;
    U32 flags = avatar->tripFlags;
    if (flags & 1) {
        avatar->tripFlags = flags & ~1;
        CAvatar__StartAnimation(self->avatar, 0x1500, 0, 0, 0, 1);
    }
}

// Pops the speed in the direction in which the avatar looks.
void SetZVel(AvatarModeRoam* self)
{
    float speed = ts_PopFloat(self->avatar->ts, 0);
    self->avatar->vel.z = speed * cosf(self->avatar->yaw);
    self->avatar->vel.x = speed * sinf(self->avatar->yaw);
}

void SetYVel(AvatarModeRoam* self)
{
    float speed = ts_PopFloat(self->avatar->ts, 0);
    self->avatar->vel.y = speed;
}

void TrackFeet_801398A4(AvatarModeRoam* self, int thread) { self->unk_28D4 = PopInt(self->avatar, thread) != 0; }

// Pushes 1 if the spine of the avatar points forward in model space, else 0. Right after a hit that threw it, the answer is the one
// that the hit left in unk_2964.
void GetProneOrientation(AvatarModeRoam* self, int thread)
{
    if (self->unk_2960) {
        int forward = self->unk_2964;
        self->unk_2960 = 0;
        if (forward) goto forward;
        PushResult(self->avatar, 0, thread);
        return;
    }
    {
        Vec3f end = BoneEnd(self->avatar, self->avatar->spineBone);
        float z = end.z;
        Vec3f start = BoneStart(self->avatar, self->avatar->spineBone);
        if (z <= start.z) goto backward;
    }
forward:
    PushResult(self->avatar, 1, thread);
    return;
backward:
    PushResult(self->avatar, 0, thread);
}

// Pushes 1 if the spine of the avatar points up, else 0.
void GetWallOrientation(AvatarModeRoam* self, int thread)
{
    Vec3f end = BoneEnd(self->avatar, self->avatar->spineBone);
    float y = end.y;
    Vec3f start = BoneStart(self->avatar, self->avatar->spineBone);
    if (y > start.y) PushResult(self->avatar, 1, thread);
    else PushResult(self->avatar, 0, thread);
}

// Pops the speed that replaces the one from the stick, in the state that runs.
void OverrideZVel_80139A34(AvatarModeRoam* self, int thread)
{
    float speed = ts_PopFloat(self->avatar->ts, thread);
    AvatarRoamState* state = OFF(GP(AvatarRoamState), self, 0x638);
    state->stickSpeed = speed;
    state->moving = 1;
}
}
