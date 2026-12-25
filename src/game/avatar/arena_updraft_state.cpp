// A copy of the state AvatarUpdraftFan_36C490 in which the stick sets a velocity. It keeps the avatar at one height over a small
// rectangle; in the Wanderlands there are no limits, the avatar sinks and the flexible camera is used.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/world.h"
#include "math/geom.h"

extern "C" {
extern const F32 lbl_80406F70;              // pi / 2
extern const F32 lbl_80406F74;              // pi / 4
}

extern template struct FunctorA<AvatarUpdraftFan_36C370>;
extern template struct FunctorB<AvatarUpdraftFan_36C370>;

AvatarUpdraftFan_36C370::AvatarUpdraftFan_36C370(CAvatar* avatar, AvatarModeUpdraft* mode)
    : AvatarUpdraftState(avatar, mode),
      on_F4(this, &AvatarUpdraftFan_36C370::On_8017BCDC),
      on_104(this, &AvatarUpdraftFan_36C370::On_8017B55C),
      on_114(this, &AvatarUpdraftFan_36C370::On_8017B568),
      on_124(this, &AvatarUpdraftFan_36C370::On_8017B558)
{
    accepted[0] = 5.0f;
    accepted[1] = -6.0f;
    accepted[2] = lbl_80406F74;
    accepted[3] = lbl_80406F74 * 0.5f;
    accepted[4] = 0.25f;
    accepted[5] = lbl_80406F74;
    accepted[6] = 5.0f;
    unk_1B4 = lbl_80406F74;
    thrust = 0.0f;
    inWanderlands = gWorld->setup->level == LEVEL_ANMLPZZL;
}

extern "C" {
// Inputs 0 and 1 do nothing.
void AvatarArenaUpdraft__IgnoreInput() {}

// Input 4 pressed: forward thrust.
void AvatarArenaUpdraft__ThrustOn(AvatarUpdraftFan_36C370* self) { self->thrust = self->FanUpdraftForwardThrust; }

// Input 4 released.
void AvatarArenaUpdraft__ThrustOff(AvatarUpdraftFan_36C370* self) { self->thrust = 0.0f; }
}

static inline void Bind(AvatarInputMap& map, int input, int event, Functor* handler) { map.handlers[input][event] = handler; }

// Registers a setting of the avatar with its default and its range.
#define SETTING(name, value, lo, hi, flag) \
    AvatarConfig__RegisterFloatSetting(&avatar->tuning, &name, #name, value, lo, hi, flag)

// The settings have the names of those of AvatarUpdraftFan_36C490.
void AvatarUpdraftFan_36C370::Init()
{
    AvatarInputMap& map = inputs;
    Bind(map, 0, 0, &on_124);
    Bind(map, 1, 0, &on_124);
    Bind(map, 0, 1, 0);
    Bind(map, 1, 1, 0);
    Bind(map, 0, 2, 0);
    Bind(map, 1, 2, 0);
    Bind(map, 4, 0, &on_104);
    Bind(map, 4, 1, &on_114);
    map.stick = &on_F4;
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
void AvatarUpdraftFan_36C370::TuningChanged()
{
    FanUpdraftMaxTurnRate = 6.0f;
    if (FanUpdraftMaxAscent < 0.0f) FanUpdraftMaxAscent = 0.0f;
    if (FanUpdraftMaxDescent > 0.0f) FanUpdraftMaxDescent = 0.0f;
    if (FanUpdraftNeutralPitch < 0.0f) FanUpdraftNeutralPitch = 0.0f;
    if (FanUpdraftNeutralPitch > lbl_80406F70) FanUpdraftNeutralPitch = lbl_80406F70;
    {
        float neutral = FanUpdraftNeutralPitch, end = lbl_80406F70, end2 = end * end, end3 = end2 * end;
        float den = end2 * neutral * neutral * (neutral - end);
        float m = (FanUpdraftMaxAscent - FanUpdraftMaxDescent) * neutral * neutral;
        float c0 = m - end2 * FanUpdraftMaxAscent;
        float c1 = end3 * FanUpdraftMaxAscent - m * neutral;
        if (!IsZero(den, c0) && !IsZero(den, c1)) {
            c0 /= den;
            c1 /= den;
            // It has to fall all the way.
            if (c1 <= 0.0f && c1 <= -3.0f * lbl_80406F74 * c0) {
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
    if (FanUpdraftBreakpointHorizPitch > lbl_80406F70) FanUpdraftBreakpointHorizPitch = lbl_80406F70;
    if (FanUpdraftBreakpointHorizSpeed < 0.0f) FanUpdraftBreakpointHorizSpeed = 0.0f;
    if (FanUpdraftPeakHorizPitch < 0.0f) FanUpdraftPeakHorizPitch = 0.0f;
    if (FanUpdraftPeakHorizPitch > lbl_80406F70) FanUpdraftPeakHorizPitch = lbl_80406F70;
    if (FanUpdraftPeakHorizSpeed < 0.0f) FanUpdraftPeakHorizSpeed = 0.0f;
    float slope = FanUpdraftBreakpointHorizPitch * FanUpdraftBreakpointHorizPitch;
    if (!IsZero(slope, FanUpdraftBreakpointHorizSpeed)) {
        F32 a[4][4], c[4], scale[4];
        S32 perm[4];
        float start = FanUpdraftBreakpointHorizPitch, peak = FanUpdraftPeakHorizPitch, end = lbl_80406F70;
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
    if (pitch < -lbl_80406F70) mode->pitchTo.want = -lbl_80406F70;
    else if (pitch > lbl_80406F70) mode->pitchTo.want = lbl_80406F70;
    else mode->pitchTo.want = pitch;
    mode->pitchTo.timeConstant = timeConstant;
}
static inline void SetBank(AvatarModeUpdraft* mode, float bank, float timeConstant)
{
    mode->bankTo.byAngle = 1;
    mode->bankTo.want = bank;
    mode->bankTo.timeConstant = timeConstant;
}
static inline void SetYaw(AvatarModeUpdraft* mode, float yaw, float timeConstant)
{
    mode->yawTo.byAngle = 1;
    mode->yawTo.want = yaw;
    mode->yawTo.timeConstant = timeConstant;
}
static inline void SetVelocity(AvatarModeUpdraft* mode, const Vec3f& velocity)
{
    mode->fixedVelocity = 1;
    mode->velocity = velocity;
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
static inline CCameraMgr* PlayerCamera(int player)
{
    // A sum of integers: with an index the compiler makes other code.
    int address = player * sizeof(CCameraMgr);
    address += (int)(CCameraMgr*)gCameraMgr;
    return (CCameraMgr*)address;
}
static inline int CanPay(AvatarInventory* inventory, float cost) { return AvatarInventory__GetAmount(inventory, AVATAR_ITEM_JUJU) >= cost; }

// The stick: the avatar flies forward and to the side with 2 units per second, 4 while it pays with juju, and leans that way.
// Outside the Wanderlands it stays at a height of 60 over a rectangle of 7.5 by 5.5 units.
extern "C" void AvatarArenaUpdraft__OnStick(AvatarUpdraftFan_36C370* self, float x, float y)
{
    float speed = 2.0f;
    if (AvatarInventory__WantsPower(self->avatar->inventory)) {
        if (CanPay(self->avatar->inventory, self->avatar->tuning.jujuMoveCostPerSecond)) {
            speed = 4.0f;
            AvatarInventory__PayJuju(self->avatar->inventory, 0, self->avatar->tuning.jujuMoveCostPerSecond * gTime.dt);
        }
    }
    SetPitch(self->mode, y * lbl_80406F70 * 0.25f, self->FanUpdraftPitchTimeConstant);
    Vec3f v = self->avatar->rot.Fwd() * y;
    v += -self->avatar->rot.Right() * x;
    v *= speed;
    if (!self->inWanderlands) {
        if (self->avatar->pos.x > -45.0f && v.x > 0.0f) v.x = 0.0f;
        if (self->avatar->pos.x < -52.5f && v.x < 0.0f) v.x = 0.0f;
        if (self->avatar->pos.z > -103.0f && Z(v) > 0.0f) SetZ(v, 0.0f);
        if (self->avatar->pos.z < -108.5f && Z(v) < 0.0f) SetZ(v, 0.0f);
        self->avatar->pos.y = 60.0f;
    }
    SetVelocity(self->mode, v);
    SetBank(self->mode, x * lbl_80406F70 * 0.25f, self->FanUpdraftPitchTimeConstant);
}

void AvatarUpdraftFan_36C370::Begin()
{
    CAvatar__SetInputMap(avatar, &inputs);
    CActor__SetAnimScriptVarInt(avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, 0x6700, 1, 1, 0, 1);
    {
        LazyValueBase* control = avatar->control;
        S32 on = 1;
        control->Set(&on);
    }
    thrust = ControllerMap__IsHeld((ControllerMap*)CAvatar__GetControllerMap(avatar), 0, 0) ? FanUpdraftForwardThrust : 0.0f;
    if (inWanderlands) {
        PlayerCamera(avatar->playerIndex)->SetMode(kFlexibleCam);
        SetYaw(mode, Rad(-90.0f), 0.001f);
    } else {
        avatar->tuning.Gravity = 0.0f;
        SetYaw(mode, 0.0f, 0.001f);
        avatar->heldWeapon = AVATAR_HOLDS_BOLAS;
    }
}

// Wanted speeds. The climb from the curves is computed as in AvatarUpdraftFan_36C490 but not used: the avatar sinks with 18
// units per second in the Wanderlands and keeps its height elsewhere.
void AvatarUpdraftFan_36C370::BeginStep(F32 dt)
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
    p = 1.57f;                          // in spite of the pitch
    AvatarUpdraft updraft;
    avatar->updraft->Get(&updraft);
    float climb = (ascentCurve[0] * p + ascentCurve[1]) * p * p + ascentCurve[2];
    climb = updraft.strength * climb - (1.0f - updraft.strength) * avatar->tuning.Gravity * FanUpdraftTimeConstant;
    float cushion = cushionSlope * updraft.bottom + FanUpdraftBottomSpeed;
    if (cushion > climb) climb = cushion;
    if (inWanderlands) {
        SetClimb(mode, -18.0f, FanUpdraftTimeConstant);
        if (gCameraMgr[avatar->playerIndex].stack.CurrentId() != kFlexibleCam)
            PlayerCamera(avatar->playerIndex)->SetMode(kFlexibleCam);
    } else {
        SetClimb(mode, 0.0f, FanUpdraftTimeConstant);
    }
    if (!(pitch > FanUpdraftBreakpointHorizPitch)) {
        SetSpeed(mode, slowSpeedFactor * p * pitch + thrust, FanUpdraftHorizontalTimeConstant);
    } else {
        float speed = ((speedCurve[0] * p + speedCurve[1]) * p + speedCurve[2]) * p + speedCurve[3] + thrust;
        if (back) SetSpeed(mode, -speed, FanUpdraftHorizontalTimeConstant);
        else SetSpeed(mode, speed, FanUpdraftHorizontalTimeConstant);
    }
    AvatarModeUpdraft__BeginStep(mode);
}

// Counts down the time for which the avatar is stunned. At the end it is visible again and the players get control back.
void AvatarUpdraftFan_36C370::AvatarState_v04()
{
    if (avatar->stunTime > 0.0f) {
        Approach(avatar->stunTime, 0.0f, gTime.dt);
        if (avatar->stunTime == 0.0f) {
            avatar->Actor_v11(0);
            CWorld__SetPlayerControl(gWorld, 1);
            CAvatar__StartAnimation(avatar, 0x6700, 1, 1, 0, 1);
        }
    }
}
