// The updraft state of an avatar in the chicken suit. Flapping makes it rise, otherwise it sinks onto a cushion of air at the
// bottom of the updraft.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/engine.h"
#include "math/geom.h"

enum { ANIM_CHICKEN_FLY = 0x100 };

extern template struct FunctorA<AvatarUpdraftChicken>;
extern template struct FunctorB<AvatarUpdraftChicken>;

extern "C" {
extern const F32 lbl_80406F70;          // pi / 2
char* CreateEmitter(const char* name, Vec3f* pos, Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
void SetScriptVarInt(CActor* actor, const char* name, int value, int thread) asm("CActor__SetAnimScriptVarInt");
}

AvatarUpdraftChicken::AvatarUpdraftChicken(CAvatar* avatar, AvatarModeUpdraft* mode)
    : AvatarUpdraftState(avatar, mode),
      on_F4(this, &AvatarUpdraftChicken::On_80156AD4),
      on_104(this, &AvatarUpdraftChicken::On_801565DC),
      on_114(this, &AvatarUpdraftChicken::On_801566A4)
{
}

// Registers a setting of the avatar with its default and its range.
#define SETTING(name, value, lo, hi) \
    AvatarConfig__RegisterFloatSetting(&avatar->tuning, &name, #name, value, lo, hi, 0)

void AvatarUpdraftChicken::Init()
{
    AvatarInputMap& map = inputs;
    Functor* flap = &on_104;
    Functor* release = &on_114;
    effect = 0;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = flap;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_RELEASED] = release;
    map.stick = &on_F4;
    SETTING(ChickenUpdraftFlapTime, 0.5f, 0.0f, 5.0f);
    SETTING(ChickenUpdraftSpeedStep, 0.5f, 0.0f, 5.0f);
    SETTING(ChickenUpdraftTargetReleasedSpeed, -1.0f, -10.0f, 10.0f);
    SETTING(ChickenUpdraftTargetPressedSpeed, 1.0f, -10.0f, 10.0f);
    SETTING(ChickenUpdraftMaxSpeed, 2.0f, -10.0f, 10.0f);
    SETTING(ChickenUpdraftOvershootSpeed, 2.2f, -10.0f, 10.0f);
    SETTING(ChickenUpdraftSpeedTau, 1.0f, 0.0f, 5.0f);
    SETTING(ChickenUpdraftTimeConstant, 0.2f, 0.0f, 2.0f);
    SETTING(ChickenUpdraftMaxTurnRate, 4.5f, 0.0f, 10.0f);
    SETTING(ChickenUpdraftMaxFlapSpeed, 1.0f, 0.0f, 10.0f);
    SETTING(ChickenUpdraftHorizontalTimeConstant, 0.0f, 0.0f, 2.0f);
    SETTING(ChickenUpdraftTurnTimeConstant, 0.0f, 0.0f, 2.0f);
    SETTING(ChickenUpdraftCushionSlope, -5.0f, -10.0f, 0.0f);
    SETTING(ChickenUpdraftCushionHeight, 0.15f, 0.0f, 2.0f);
}

extern "C" {
// A pressed: a stroke adds to the speed. Without an updraft of at least 1 unit there is nothing to gain.
void AvatarUpdraftChicken__FlapPressed(AvatarUpdraftChicken* self)
{
    self->flapPressed = 1;
    SetScriptVarInt(self->avatar, "chickenFlap", 1, 0);
    AvatarUpdraft updraft;
    self->flapTimeLeft = self->ChickenUpdraftFlapTime;
    self->avatar->updraft->Get(&updraft);
    if (updraft.top - updraft.bottom < 1.0f) {
        self->speed = 0.0f;
    } else {
        float speed = self->speed + self->ChickenUpdraftSpeedStep;
        self->speed = speed;
        if (speed > self->ChickenUpdraftOvershootSpeed) self->speed = self->ChickenUpdraftOvershootSpeed;
    }
}

// A released.
void AvatarUpdraftChicken__FlapReleased(AvatarUpdraftChicken* self) { self->flapPressed = 0; }
}

// Lets the pitch approach an angle, at most a quarter turn.
static inline void SetPitch(AvatarModeUpdraft* mode, float angle, float timeConstant)
{
    mode->pitchTo.byAngle = 1;
    if (angle < -lbl_80406F70) mode->pitchTo.want = -lbl_80406F70;
    else if (angle > lbl_80406F70) mode->pitchTo.want = lbl_80406F70;
    else mode->pitchTo.want = angle;
    mode->pitchTo.timeConstant = timeConstant;
}

// The first speed follows from the glide of the chicken form, a share between the released and the maximum speed.
void AvatarUpdraftChicken::Begin()
{
    effect = CreateEmitter("Suit_Displacement", &avatar->CActor::pos, &avatar->vel, 0, 0, 0, 0, 0, -1);
    SetScriptVarInt(avatar, "chickenFlap", 0, 0);
    flapTimeLeft = 0.0f;
    flapPressed = ControllerMap__IsHeld((ControllerMap*)CAvatar__GetControllerMap(avatar), 0, 0);
    F32 share;
    avatar->chickenMeter->Get(&share);
    speed = share * (ChickenUpdraftMaxSpeed - ChickenUpdraftTargetReleasedSpeed) + ChickenUpdraftTargetReleasedSpeed;
    CAvatar__SetInputMap(avatar, &inputs);
    SetScriptVarInt(avatar, "underControl", 1, 0);
    SetScriptVarInt(avatar, "onGround", 0, 0);
    CAvatar__StartAnimation(avatar, ANIM_CHICKEN_FLY, 1, 1, 0, 1);
    S32 control = 1;
    avatar->control->Set(&control);
    SetPitch(mode, 0.0f, 0.0f);
    centred = 0;
}

// The climb is the speed times the strength of the updraft, less a part of the gravity where it is weak. The cushion at the
// bottom keeps it from falling faster.
void AvatarUpdraftChicken::BeginStep(F32 dt)
{
    float climb = speed;
    if (climb > ChickenUpdraftMaxSpeed) climb = ChickenUpdraftMaxSpeed;
    AvatarUpdraft updraft;
    avatar->updraft->Get(&updraft);
    float timeConstant = ChickenUpdraftTimeConstant;
    climb = updraft.strength * climb - (1.0f - updraft.strength) * avatar->tuning.Gravity * timeConstant;
    float cushion = ChickenUpdraftCushionSlope * (updraft.bottom - ChickenUpdraftCushionHeight) + ChickenUpdraftTargetReleasedSpeed;
    if (cushion > climb) climb = cushion;
    AvatarModeUpdraft* m = mode;
    m->climb = climb;
    m->climbTimeConstant = timeConstant;
    AvatarModeUpdraft__BeginStep(mode);
}

// The speed approaches ChickenUpdraftTargetPressedSpeed, or 0 where the updraft is lower than 1 unit. The wings rest when the
// time of the stroke is over.
void AvatarUpdraftChicken::AfterSteps()
{
    float dt = gTime.smoothDt;
    AvatarUpdraft updraft;
    avatar->updraft->Get(&updraft);
    float target;
    if (updraft.top - updraft.bottom < 1.0f) target = 0.0f;
    else target = ChickenUpdraftTargetPressedSpeed;
    float tau = ChickenUpdraftSpeedTau;
    float weight = tau + dt;
    float sum = speed * tau + target * dt;
    if (!IsZero(weight, sum)) speed = sum / weight;
    if (flapTimeLeft > 0.0f) {
        flapTimeLeft -= dt;
        if (flapTimeLeft <= 0.0f) {
            flapTimeLeft = 0.0f;
            SetScriptVarInt(avatar, "chickenFlap", 0, 0);
        }
    }
}

// Gives the glide of the chicken form the share that Begin reads.
void AvatarUpdraftChicken::End()
{
    if (effect) ParticleEmitter__Kill((U32)effect);
    float last = ChickenUpdraftOvershootSpeed;
    float released = ChickenUpdraftTargetReleasedSpeed;
    speed = last;
    float share = (last - released) / (ChickenUpdraftMaxSpeed - released);
    LazyValueBase* meter = avatar->chickenMeter;
    F32 value = share;
    meter->Set(&value);
}

static inline void SetYawRate(AvatarModeUpdraft* mode, float rate, float timeConstant)
{
    mode->yawTo.byAngle = 0;
    mode->yawTo.want = rate;
    mode->yawTo.timeConstant = timeConstant;
}
static inline void SetSpeed(AvatarModeUpdraft* mode, float speed, float timeConstant)
{
    mode->speed = speed;
    mode->speedTimeConstant = timeConstant;
}
static inline void FixVelocity(AvatarModeUpdraft* mode, const Vec3f& velocity)
{
    mode->fixedVelocity = 1;
    mode->velocity = velocity;
}
static inline void FreeVelocity(AvatarModeUpdraft* mode)
{
    mode->fixedVelocity = 0;
    ZeroVec(mode->velocity);
}

// The stick. First the avatar is pulled with 2 units per second to the axis of the updraft, until it is within 0.2 of it. From
// then on the stick moves it back and forth.
extern "C" void AvatarUpdraftChicken__Stick(AvatarUpdraftChicken* self, float x, float y)
{
    Vec3f toAxis;
    AvatarUpdraft updraft;
    self->avatar->updraft->Get(&updraft);
    if (!self->centred) {
        toAxis = updraft.pos - self->avatar->CActor::pos;
        Yaw(toAxis);
        if (LenSqXZ(toAxis) > 0.2f * 0.2f && !(updraft.top - updraft.bottom < 1.0f)) {
            toAxis.Normalize();
            toAxis = toAxis * 2.0f;
            FixVelocity(self->mode, toAxis);
            SetYawRate(self->mode, -x * self->ChickenUpdraftMaxTurnRate, self->ChickenUpdraftTurnTimeConstant);
        } else {
            FreeVelocity(self->mode);
            SetYawRate(self->mode, -x * self->ChickenUpdraftMaxTurnRate, self->ChickenUpdraftTurnTimeConstant);
            SetSpeed(self->mode, 0.0f, 0.1f);
            self->centred = 1;
        }
    } else {
        AvatarRoamChicken__SetCamera(&self->avatar->roamMode.chicken, 1);
        if (Abs(x) < 0.0001f) x = 0.0f;
        SetYawRate(self->mode, -x * self->ChickenUpdraftMaxTurnRate, self->ChickenUpdraftTurnTimeConstant);
        SetSpeed(self->mode, y * self->ChickenUpdraftMaxFlapSpeed, self->ChickenUpdraftHorizontalTimeConstant);
    }
}

// What the state writes into a saved game.
struct ChickenUpdraftRecord {
    F32 speed;
    F32 flapTime;
    S32 unused[2];
};

int AvatarUpdraftChicken::GetSaveSize() { return sizeof(ChickenUpdraftRecord); }

int AvatarUpdraftChicken::Save(void* data, int save)
{
    ChickenUpdraftRecord* record = (ChickenUpdraftRecord*)data;
    if (save) {
        record->speed = speed;
        record->flapTime = flapTimeLeft;
    } else {
        Begin();
        if (flapPressed) {
            float time = record->flapTime;
            flapTimeLeft = time;
            if (time > 0.0f) SetScriptVarInt(avatar, "chickenFlap", 1, 0);
        }
        speed = record->speed;
    }
    return AvatarUpdraftChicken::GetSaveSize();
}
