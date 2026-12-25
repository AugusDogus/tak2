// The updraft state of an avatar in the squirrel form: a glide with lift and drag, steered by pitch.
#define OWNS_80154C30
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/query.h"
#include "game/world.h"
#include "math/geom.h"

enum {
    kAnimGlideStart = 0x1D00,
    kAnimGlide = 0x5400
};

extern template struct FunctorA<AvatarUpdraftSquirrel>;
extern template struct FunctorB<AvatarUpdraftSquirrel>;

extern "C" {
extern const F32 lbl_80406F70;          // pi / 2
extern F32 lbl_80406F8C;                // 180 / pi
extern F32 lbl_80405C54;                // forward acceleration of the last step
void SetAnimVar(CActor* actor, const char* name, int value, int) asm("CActor__SetAnimScriptVarInt");

void AvatarItemUse__Begin(AvatarItemUse* self, const char* name);
void AvatarItemUse__BeginStep(AvatarItemUse* self);
void AvatarItemUse__AfterSteps(AvatarItemUse* self, float costScale);
void AvatarItemUse__End(AvatarItemUse* self);
void AvatarUpdraftSquirrel__EndUpdraft(AvatarUpdraftSquirrel* self);
}

inline void* operator new(unsigned, void* p) { return p; }

// AvatarUpdraftSquirrel::unk_F4 is an AvatarItemUse.
static inline AvatarItemUse* ItemUse(AvatarUpdraftSquirrel* self) { return (AvatarItemUse*)self->unk_F4; }
// It is constructed before the three handlers.
static inline AvatarUpdraftSquirrel* WithItemUse(AvatarUpdraftSquirrel* self, CAvatar* avatar)
{
    new (self->unk_F4) AvatarItemUse(avatar, &self->inputs);
    return self;
}

AvatarUpdraftSquirrel::AvatarUpdraftSquirrel(CAvatar* avatar, AvatarModeUpdraft* mode)
    : AvatarUpdraftState(avatar, mode),
      on_104(WithItemUse(this, avatar), &AvatarUpdraftSquirrel::On_80157B38),
      on_114(this, &AvatarUpdraftSquirrel::On_80157384),
      on_124(this, &AvatarUpdraftSquirrel::On_80157404)
{
}

// Registers a setting of the avatar with its default and its range.
#define SETTING(name, value, lo, hi, flag) \
    AvatarConfig__RegisterFloatSetting((char*)&avatar->tuning, (char*)&name, #name, value, lo, hi, flag)

void AvatarUpdraftSquirrel::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[4][0] = &on_114;
    map.handlers[4][1] = &on_124;
    map.stick = &on_104;
    SETTING(SquirrelUpdraftMaxPitch, 45.0f, 0.0f, 90.0f, 0);
    SETTING(SquirrelUpdraftUpdraftScale, 0.1f, 0.0f, 1.0f, 0);
    SETTING(SquirrelUpdraftPitchTimeConstant, 0.05f, 0.0f, 1.0f, 0);
    SETTING(SquirrelUpdraftMaxTurnRate, 6.0f, 0.0f, 10.0f, 0);
    SETTING(SquirrelUpdraftVerticalTimeConstant, 0.0f, 0.0f, 2.0f, 0);
    SETTING(SquirrelUpdraftMinForwardThrust, 5.0f, 0.0f, 10.0f, 0);
    SETTING(SquirrelUpdraftHorizontalTimeConstant, 0.0f, 0.0f, 2.0f, 0);
    SETTING(SquirrelUpdraftTurnTimeConstant, 0.0f, 0.0f, 2.0f, 0);
    SETTING(SquirrelUpdraftInducedDragCoefficient, 3.0f, 0.0f, 10.0f, 1);
    SETTING(SquirrelUpdraftParasiticDragCoefficient, 0.5f, 0.0f, 1.0f, 1);
    SETTING(SquirrelUpdraftLiftCoefficient, 0.5f, 0.0f, 1.0f, 1);
    SETTING(SquirrelUpdraftNeutralPitch, 10.0f, -45.0f, 45.0f, 1);
    SETTING(SquirrelUpdraftInverseMassKG, 1.0f, 0.1f, 100.0f, 1);
    SETTING(SquirrelUpdraftMaxAOA, 15.0f, 10.0f, 20.0f, 1);
    SETTING(SquirrelUpdraftLiftCoefficientSlope, 0.1f, 0.05f, 2.0f, 1);
    SETTING(SquirrelUpdraftSRho, 1.0f, 0.0f, 10.0f, 1);
    SETTING(SquirrelUpdraftGravity, 9.8f, 0.0f, 20.0f, 1);
    SETTING(SquirrelUpdraftLiftMinimum, 2.0f, 0.0f, 10.0f, 1);
    SETTING(SquirrelUpdraftOutsideOfEnvelopeFactor, 10.0f, 0.0f, 20.0f, 1);
    SETTING(SquirrelUpdraftMaxDescent, -6.0f, 0.0f, -20.0f, 1);
    SETTING(SquirrelUpdraftfixAscent, 1.35f, 1.0f, 2.0f, 1);
}

void AvatarUpdraftSquirrel::TuningChanged() {}

extern "C" {
// Button pressed: flaps, in a weak updraft that starts at the floor.
void AvatarUpdraftSquirrel__FlapPressed(AvatarUpdraftSquirrel* self)
{
    F32 floor;
    SetAnimVar(self->avatar, "squirrelFlap", 1, 0);
    self->avatar->floorHeight->Get(&floor);
    CAvatar* avatar = self->avatar;
    CAvatar__SetUpdraft((char*)avatar, self->SquirrelUpdraftUpdraftScale, floor, 10000.0f, &avatar->CActor::pos);
}

// Button released, except while the game is paused.
void AvatarUpdraftSquirrel__FlapReleased(AvatarUpdraftSquirrel* self)
{
    if (gTime.mode != Clock::kPaused) AvatarUpdraftSquirrel__EndUpdraft(self);
}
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
static inline void FreeVelocity(AvatarModeUpdraft* mode)
{
    mode->fixedVelocity = 0;
    ZeroVec(mode->velocity);
}
static inline int Level() { return gWorld->setup->level; }

// The dinky game Glide Ride has a flight model of its own.
void AvatarUpdraftSquirrel::Begin()
{
    AvatarItemUse__Begin(ItemUse(this), "AnmlBoundSq");
    CAvatar__SetInputMap(avatar, &inputs);
    SetAnimVar(avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, kAnimGlideStart, 1, 1, 0, 1);
    S32 control = 1;
    avatar->control->Set(&control);
    SetAnimVar(avatar, "onGround", 0, 0);
    SetAnimVar(avatar, "squirrelFlap", 1, 0);
    CAvatar__StartAnimation(avatar, kAnimGlide, 0, 0, 0, 1);
    SetPitch(mode, 0.0f, 0.0f);
    FreeVelocity(mode);
    if (Level() == LEVEL_D_GLIDE) {
        SquirrelUpdraftMaxPitch = 40.0f;
        SquirrelUpdraftOutsideOfEnvelopeFactor = 0.0f;
        SquirrelUpdraftLiftCoefficient = 0.12f;
        SquirrelUpdraftTurnTimeConstant = 0.22f;
    }
}

void AvatarUpdraftSquirrel::BeginStep(F32 dt)
{
    AvatarModeUpdraft__BeginStep(mode);
    AvatarItemUse__BeginStep(ItemUse(this));
}

// Lift coefficient for an angle of attack in degrees. It rises up to SquirrelUpdraftMaxAOA and falls again from there; beyond
// twice that angle the excess goes to *excess. Below 0 there is no lift, but half the slope in Glide Ride.
extern "C" float AvatarUpdraftSquirrel__LiftCoefficient(AvatarUpdraftSquirrel* self, F32* excess, float angle)
{
    float lift = self->SquirrelUpdraftLiftMinimum;
    if (angle < 0.0f) {
        if (Level() == LEVEL_D_GLIDE) lift += self->SquirrelUpdraftLiftCoefficientSlope * angle * 0.5f;
        else lift = 0.0f;
        *excess = 0.0f;
    } else if (angle > 0.0f && angle <= self->SquirrelUpdraftMaxAOA) {
        lift += self->SquirrelUpdraftLiftCoefficientSlope * angle;
        *excess = 0.0f;
    } else if (angle > self->SquirrelUpdraftMaxAOA && angle <= self->SquirrelUpdraftMaxAOA * 2.0f) {
        lift += self->SquirrelUpdraftLiftCoefficientSlope * 2.0f * self->SquirrelUpdraftMaxAOA
            + -self->SquirrelUpdraftLiftCoefficientSlope * angle;
        *excess = 0.0f;
    } else if (angle > self->SquirrelUpdraftMaxAOA * 2.0f) {
        *excess = angle - self->SquirrelUpdraftMaxAOA * 2.0f;
    }
    return lift;
}

static inline float Climb(const Vec3f& v) { float y = v.y; return Atan2(y, LenXZ(v)); }
// Gravity is stronger on the way up.
static inline float Gravity(AvatarUpdraftSquirrel* self, float velY)
{
    float gravity = self->SquirrelUpdraftGravity;
    float scale = 1.0f;
    if (velY > 0.0f) scale = self->SquirrelUpdraftfixAscent;
    return gravity * scale;
}
static inline void SetClimb(AvatarModeUpdraft* mode, float climb, float timeConstant)
{
    mode->climb = climb;
    mode->climbTimeConstant = timeConstant;
}
static inline void SetSpeed(AvatarModeUpdraft* mode, float speed, float timeConstant)
{
    mode->speed = speed;
    mode->speedTimeConstant = timeConstant;
}

// The angle between the pitch and the flight path gives lift and drag, both by the square of the speed. The three values named
// unused are computed, but have no effect.
void AvatarUpdraftSquirrel::Step(F32 dt)
{
    float pitch = mode->pitch;
    float unusedSin = sinf(pitch);
    float unusedCos = cosf(pitch);
    AvatarUpdraft updraft;              // not used
    avatar->updraft->Get(&updraft);
    float speedSq = LenSq(avatar->vel);
    float unusedSpeed = LenXZ(avatar->vel);
    float path = -(Climb(avatar->vel) * lbl_80406F8C);      // degrees, positive on the way down
    float pathSin = sinf(Rad(path));
    float pathCos = cosf(Rad(path));
    float liftFactor = AvatarUpdraftSquirrel__LiftCoefficient(this, &unk_190, path - pitch * lbl_80406F8C);
    float rho = SquirrelUpdraftSRho;
    float dragFactor = SquirrelUpdraftParasiticDragCoefficient + liftFactor * liftFactor / SquirrelUpdraftInducedDragCoefficient;
    float lift = liftFactor * rho * speedSq;
    float drag = dragFactor * speedSq;
    float step = gTime.dt;
    float velY = avatar->vel.y;
    float climb = (SquirrelUpdraftInverseMassKG * (lift * pathCos + drag * pathSin) - Gravity(this, velY)) * step + velY;
    if (climb < SquirrelUpdraftMaxDescent) climb = SquirrelUpdraftMaxDescent;
    float forward = lift * pathSin - drag * pathCos;
    SetClimb(mode, climb, SquirrelUpdraftVerticalTimeConstant);
    lbl_80405C54 = SquirrelUpdraftInverseMassKG * forward;
    float speed = lbl_80405C54 * step + LenXZ(avatar->vel);
    speed += unk_190 * step * SquirrelUpdraftOutsideOfEnvelopeFactor;
    if (speed < SquirrelUpdraftMinForwardThrust) speed = SquirrelUpdraftMinForwardThrust;
    SetSpeed(mode, speed, SquirrelUpdraftHorizontalTimeConstant);
    AvatarUpdraftState::Step(dt);
}

// The updraft, and with it the state, ends when the form ends and on ground that is not too steep. The limit compares a cosine
// with 45 degrees in radians (0.785), so it lies at 38 degrees.
void AvatarUpdraftSquirrel::AfterSteps()
{
    AvatarItemUse__AfterSteps(ItemUse(this), 2.0f);
    avatar->isOnGround->Get(&onGround);
    if (onGround) {
        RayHit hit;
        avatar->groundHit->Get(&hit);
        if (hit.surface != 0xFF && hit.normal.y >= Rad(45.0f)) AvatarUpdraftSquirrel__EndUpdraft(this);
    }
    if (avatar->inventory->guise != AVATAR_ITEM_SQUIRREL) AvatarUpdraftSquirrel__EndUpdraft(this);
    SetAnimVar(avatar, "squirrelFlap", 1, 0);
}

// Ends the updraft.
extern "C" void AvatarUpdraftSquirrel__EndUpdraft(AvatarUpdraftSquirrel* self)
{
    CAvatar* avatar = self->avatar;
    CAvatar__SetUpdraft((char*)avatar, -1.0f, 100.0f, 1000.0f, &avatar->CActor::pos);
}

void AvatarUpdraftSquirrel::End()
{
    AvatarItemUse__End(ItemUse(this));
    CAvatar* a = avatar;
    if (a->inventory->guise == AVATAR_ITEM_SQUIRREL) SetAnimVar(a, "squirrelFlap", 0, 0);
    AvatarUpdraftSquirrel__EndUpdraft(this);
}

static inline void SetYawRate(AvatarModeUpdraft* mode, float rate, float timeConstant)
{
    mode->yawTo.byAngle = 0;
    mode->yawTo.want = rate;
    mode->yawTo.timeConstant = timeConstant;
}

// The stick. Beyond the largest angle of attack the nose goes down by itself.
extern "C" void AvatarUpdraftSquirrel__Stick(AvatarUpdraftSquirrel* self, float x, float y)
{
    float pitch = Rad(self->SquirrelUpdraftNeutralPitch) + y * Rad(self->SquirrelUpdraftMaxPitch)
        + self->unk_190 * gTime.dt * self->SquirrelUpdraftOutsideOfEnvelopeFactor;
    SetPitch(self->mode, pitch, self->SquirrelUpdraftPitchTimeConstant);
    SetYawRate(self->mode, -x * self->SquirrelUpdraftMaxTurnRate, self->SquirrelUpdraftTurnTimeConstant);
}
