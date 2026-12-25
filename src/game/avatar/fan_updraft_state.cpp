// The avatar mode that does nothing (mode 1), and the state that flies in the updraft of a fan.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/engine.h"
#include "math/geom.h"

enum { ANIM_FAN_FLY = 0x1D00 };

extern template struct FunctorA<AvatarUpdraftFan>;
extern template struct FunctorB<AvatarUpdraftFan>;

AvatarIdleMode::AvatarIdleMode(CAvatar* avatar) : AvatarMode(avatar), state(avatar) { active = 0; }

// The avatar gets no input in this mode.
AvatarState* AvatarIdleMode::Begin()
{
    CAvatar__SetInputMap(avatar, 0);
    return &state;
}

AvatarUpdraftFan::AvatarUpdraftFan(CAvatar* avatar, AvatarModeUpdraft* mode)
    : AvatarUpdraftState(avatar, mode),
      on_F4(this, &AvatarUpdraftFan::On_8011EFE4),
      on_104(this, &AvatarUpdraftFan::On_8011E8A0),
      on_114(this, &AvatarUpdraftFan::On_8011E8AC)
{
    accepted[0] = 5.0f;
    accepted[1] = -6.0f;
    accepted[2] = kQuarterPI;
    accepted[3] = kQuarterPI * 0.5f;
    accepted[4] = 0.25f;
    accepted[5] = kQuarterPI;
    accepted[6] = 5.0f;
}

extern "C" {
// A pressed: forward thrust.
void AvatarUpdraftFan__OnThrust(AvatarUpdraftFan* self) { self->thrust = self->FanUpdraftForwardThrust; }

// A released.
void AvatarUpdraftFan__OnThrustEnd(AvatarUpdraftFan* self) { self->thrust = 0.0f; }
}

// Registers a setting of the avatar with its default and its range.
#define SETTING(name, value, lo, hi, flag) \
    AvatarConfig__RegisterFloatSetting(&avatar->tuning, &name, #name, value, lo, hi, flag)

void AvatarUpdraftFan::Init()
{
    Functor* press = &on_104;
    Functor* release = &on_114;
    Functor* stick = &on_F4;
    AvatarInputMap& map = inputs;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = press;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_RELEASED] = release;
    map.stick = stick;
    SETTING(FanUpdraftMaxAscent, 5.0f, 0.0f, 20.0f, 1);
    SETTING(FanUpdraftMaxDescent, -6.0f, -20.0f, 0.0f, 1);
    SETTING(FanUpdraftNeutralPitch, 0.785f, 0.0f, 1.57f, 1);
    SETTING(FanUpdraftBreakpointHorizPitch, 0.393f, 0.0f, 1.57f, 1);
    SETTING(FanUpdraftBreakpointHorizSpeed, 0.5f, 0.0f, 20.0f, 1);
    SETTING(FanUpdraftPeakHorizPitch, 0.785f, 0.0f, 1.57f, 1);
    SETTING(FanUpdraftPeakHorizSpeed, 5.0f, 0.0f, 20.0f, 1);
    SETTING(FanUpdraftMaxPitchRate, 6.0f, 0.0f, 10.0f, 0);
    SETTING(FanUpdraftPitchTimeConstant, 0.05f, 0.0f, 1.0f, 0);
    SETTING(FanUpdraftMaxTurnRate, 6.0f, 0.0f, 10.0f, 0);
    SETTING(FanUpdraftTimeConstant, 0.2f, 0.0f, 2.0f, 0);
    SETTING(FanUpdraftForwardThrust, 20.0f, 0.0f, 100.0f, 0);
    SETTING(FanUpdraftHorizontalTimeConstant, 1.0f, 0.0f, 2.0f, 0);
    SETTING(FanUpdraftTurnTimeConstant, 0.0f, 0.0f, 2.0f, 0);
    SETTING(FanUpdraftBottomSpeed, 0.5f, 0.0f, 5.0f, 1);
    SETTING(FanUpdraftCushionHeight, 0.75f, 0.1f, 5.0f, 1);
}

// Fits the two curves of the settings. Settings that give no usable curve go back to the last accepted ones.
// Climb over the pitch p: ascentCurve, (c0 * p + c1) * p * p + c2, is MaxAscent at pitch 0, 0 at NeutralPitch and MaxDescent at
// a quarter turn. Horizontal speed: ascentSlope * p * p up to the breakpoint, then the cubic speedCurve through the breakpoint
// and the peak (where it is level) down to 0 at a quarter turn.
void AvatarUpdraftFan::TuningChanged()
{
    if (FanUpdraftMaxAscent < 0.0f) FanUpdraftMaxAscent = 0.0f;
    if (FanUpdraftMaxDescent > 0.0f) FanUpdraftMaxDescent = 0.0f;
    if (FanUpdraftNeutralPitch < 0.0f) FanUpdraftNeutralPitch = 0.0f;
    if (FanUpdraftNeutralPitch > kHalfPI) FanUpdraftNeutralPitch = kHalfPI;
    {
        float neutral = FanUpdraftNeutralPitch, end = kHalfPI, end2 = end * end, end3 = end2 * end;
        float den = end2 * neutral * neutral * (neutral - end);
        float m = (FanUpdraftMaxAscent - FanUpdraftMaxDescent) * neutral * neutral;
        float c0 = m - end2 * FanUpdraftMaxAscent;
        float c1 = end3 * FanUpdraftMaxAscent - m * neutral;
        if (!IsZero(den, c0) && !IsZero(den, c1)) {
            c0 /= den;
            c1 /= den;
            // It has to fall all the way.
            if (c1 <= 0.0f && c1 <= -3.0f * kQuarterPI * c0) {
                ascentCurve[0] = c0;
                ascentCurve[1] = c1;
                ascentCurve[2] = FanUpdraftMaxAscent;
                accepted[0] = FanUpdraftMaxAscent;
                accepted[1] = FanUpdraftMaxDescent;
                accepted[2] = FanUpdraftNeutralPitch;
            }
        }
    }
    FanUpdraftMaxAscent = accepted[0];
    FanUpdraftMaxDescent = accepted[1];
    FanUpdraftNeutralPitch = accepted[2];

    if (FanUpdraftBreakpointHorizPitch < 0.0f) FanUpdraftBreakpointHorizPitch = 0.0f;
    if (FanUpdraftBreakpointHorizPitch > kHalfPI) FanUpdraftBreakpointHorizPitch = kHalfPI;
    if (FanUpdraftBreakpointHorizSpeed < 0.0f) FanUpdraftBreakpointHorizSpeed = 0.0f;
    if (FanUpdraftPeakHorizPitch < 0.0f) FanUpdraftPeakHorizPitch = 0.0f;
    if (FanUpdraftPeakHorizPitch > kHalfPI) FanUpdraftPeakHorizPitch = kHalfPI;
    if (FanUpdraftPeakHorizSpeed < 0.0f) FanUpdraftPeakHorizSpeed = 0.0f;
    float slope = FanUpdraftBreakpointHorizPitch * FanUpdraftBreakpointHorizPitch;
    if (!IsZero(slope, FanUpdraftBreakpointHorizSpeed)) {
        F32 a[4][4], c[4], scale[4];
        S32 perm[4];
        float start = FanUpdraftBreakpointHorizPitch, peak = FanUpdraftPeakHorizPitch, end = kHalfPI;
        slope = FanUpdraftBreakpointHorizSpeed / slope;
        a[0][3] = 1.0f; a[0][2] = start; a[0][1] = start * start; a[0][0] = start * start * start;
        a[1][3] = 1.0f; a[1][2] = peak; a[1][1] = peak * peak; a[1][0] = peak * peak * peak;
        a[2][3] = 1.0f; a[2][2] = end; a[2][1] = end * end; a[2][0] = end * end * end;
        a[3][3] = 0.0f; a[3][2] = 1.0f; a[3][1] = 2.0f * peak; a[3][0] = 3.0f * peak * peak;
        c[0] = FanUpdraftBreakpointHorizSpeed; c[1] = FanUpdraftPeakHorizSpeed; c[2] = 0.0f; c[3] = 0.0f;
        if (MathUtil__SolveLinearSystem(a[0], c, (int*)perm, scale, 4, 0.0001f)) {
            float p = FanUpdraftBreakpointHorizPitch;
            float startSlope = (3.0f * c[0] * p + 2.0f * c[1]) * p + c[2];
            float endSlope = (3.0f * c[0] * end + 2.0f * c[1]) * end + c[2];
            if (startSlope >= 2.0f * slope * p && endSlope <= 0.0f) {
                slowSpeedFactor = slope;
                speedCurve[0] = c[0];
                speedCurve[1] = c[1];
                speedCurve[2] = c[2];
                speedCurve[3] = c[3];
                accepted[3] = FanUpdraftBreakpointHorizPitch;
                accepted[4] = FanUpdraftBreakpointHorizSpeed;
                accepted[5] = FanUpdraftPeakHorizPitch;
                accepted[6] = FanUpdraftPeakHorizSpeed;
            }
        }
    }
    FanUpdraftBreakpointHorizPitch = accepted[3];
    FanUpdraftBreakpointHorizSpeed = accepted[4];
    FanUpdraftPeakHorizPitch = accepted[5];
    FanUpdraftPeakHorizSpeed = accepted[6];
    cushionSlope = -FanUpdraftBottomSpeed / FanUpdraftCushionHeight;
}

static inline void SetPitch(AvatarModeUpdraft* mode, float pitch, float timeConstant)
{
    mode->pitchTo.byAngle = 1;
    if (pitch < -kHalfPI) mode->pitchTo.want = -kHalfPI;
    else if (pitch > kHalfPI) mode->pitchTo.want = kHalfPI;
    else mode->pitchTo.want = pitch;
    mode->pitchTo.timeConstant = timeConstant;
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
static inline void SetClimb(AvatarModeUpdraft* mode, float climb, float timeConstant)
{
    mode->climb = climb;
    mode->climbTimeConstant = timeConstant;
}

// The stick: y is the pitch, x the turn rate.
extern "C" void AvatarUpdraftFan__OnStick(AvatarUpdraftFan* self, float x, float y)
{
    SetPitch(self->mode, y * kHalfPI, self->FanUpdraftPitchTimeConstant);
    SetYawRate(self->mode, -x * self->FanUpdraftMaxTurnRate, self->FanUpdraftTurnTimeConstant);
}

void AvatarUpdraftFan::Begin()
{
    CAvatar__SetInputMap(avatar, &inputs);
    CActor__SetAnimScriptVarInt(avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, ANIM_FAN_FLY, 1, 1, 0, 1);
    LazyValueBase* control = avatar->control;
    S32 on = 1;
    control->Set(&on);
    float pushed;
    if (ControllerMap__IsHeld((ControllerMap*)CAvatar__GetControllerMap(avatar), 0, 0)) pushed = FanUpdraftForwardThrust;
    else pushed = 0.0f;
    thrust = pushed;
}

// Wanted speeds from the pitch. Where the updraft is weak gravity takes over; near its bottom the avatar climbs at least
// with the speed of the cushion.
void AvatarUpdraftFan::BeginStep(F32 dt)
{
    float pitch = mode->pitch;
    float p;
    int back;
    if (!(pitch < 0.0f)) {
        p = pitch;
        back = 0;
    } else {
        p = -pitch;
        back = 1;
    }
    AvatarUpdraft updraft;
    avatar->updraft->Get(&updraft);
    float climb = (ascentCurve[0] * p + ascentCurve[1]) * p * p + ascentCurve[2];
    climb = updraft.strength * climb - (1.0f - updraft.strength) * avatar->tuning.Gravity * FanUpdraftTimeConstant;
    float cushion = cushionSlope * updraft.bottom + FanUpdraftBottomSpeed;
    if (cushion > climb) climb = cushion;
    SetClimb(mode, climb, FanUpdraftTimeConstant);
    if (!(pitch > FanUpdraftBreakpointHorizPitch)) {
        SetSpeed(mode, slowSpeedFactor * p * pitch + thrust, FanUpdraftHorizontalTimeConstant);
    } else {
        float speed = ((speedCurve[0] * p + speedCurve[1]) * p + speedCurve[2]) * p + speedCurve[3] + thrust;
        if (back) SetSpeed(mode, -speed, FanUpdraftHorizontalTimeConstant);
        else SetSpeed(mode, speed, FanUpdraftHorizontalTimeConstant);
    }
    AvatarModeUpdraft__BeginStep(mode);
}
