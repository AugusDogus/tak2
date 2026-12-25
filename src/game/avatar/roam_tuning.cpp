// The settings of the roam mode: their names, defaults and limits, the set in use, and how the avatar moves on a surface.
#define OWNS_8013C9B0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/events.h"

// Sent when a setting has changed; the modes and states then get TuningChanged.
enum { kEventTuningChanged = 0x10010 };

extern "C" {
extern GP(SurfaceRecordOf<AvatarSurface>) avatarSurfaces asm("lbl_8040513C");   // from tables\AvaSurf.tbd

// These bind a member to a name in the section of the variable file and set the default. If notify is set, a change of the
// value sends kEventTuningChanged. If *section is null, only the default is set.
void RegisterFloat(GP(char)* section, F32* value, const char* name, float def, float min, float max, int notify)
    asm("AvatarConfig__RegisterFloatSetting");
void RegisterInt(GP(char)* section, S32* value, const char* name, int def, int min, int max, int notify)
    asm("AvatarConfig__RegisterIntSetting");
void RegisterString(GP(char)* section, char* value, const char* name, const char* def, int size, int notify)
    asm("AvatarConfig__RegisterStringSetting");
// 0 if the pair is not in the table.
AvatarSurface* FindAvatarSurface(SurfaceRecordOf<AvatarSurface>* surfaces, int avatarType, int surface) asm("AvatarSurfaceRecord__Find");

// The names of the settings are those of the members, with the name of the set in front.
#define REGISTER_FLOAT(member, def, min, max, notify) RegisterFloat(section, &self->member, #member, def, min, max, notify)
#define REGISTER_FLOAT_OF(set, member, def, min, max, notify) \
    RegisterFloat(section, &self->set.member, #set #member, def, min, max, notify)
#define REGISTER_SURFACE(form) \
    RegisterString(section, self->form.Surface, #form "Surface", "", 20, 1); \
    self->form.surfaceId = -1

// Binds all settings.
void AvatarRoamTuning__Register(AvatarRoamTuning* self, GP(char)* section)
{
    REGISTER_SURFACE(Upright);
    REGISTER_FLOAT_OF(Upright, StepHeight, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Upright, CollisionBuffer, 0.02f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Upright, JumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Upright, DoubleJumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Upright, JumpHeights, 6.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Upright, JumpMaxInputTime, 0.2f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Upright, JumpIntervalBoost, 0.9f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Upright, MidAirDashDeltaYSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Upright, MidAirDashDeltaZSpeed, 10.0f, 0.0f, 20.0f, 0);
    REGISTER_FLOAT_OF(Upright, MidAirDashTimeOut, 5.0f, 0.0f, 30.0f, 0);
    REGISTER_FLOAT_OF(Upright, DoubleJumpYVelocityThreshold, -4.0f, -20.0f, 0.0f, 0);
    REGISTER_FLOAT_OF(Upright, SupportMass, 70.0f, 0.0f, 500.0f, 0);
    REGISTER_FLOAT_OF(Upright, TrampJumpScale, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Upright, TrampRoamSpeedLimit, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Upright, TrampRoamScale, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Upright, MaxSlopeDeg, 70.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Upright, SlickSlopeDeg, 50.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Upright, SurfaceSampleRadius, 0.25f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Upright, HardFallSpeed, -7.0f, -20.0f, 0.0f, 1);
    REGISTER_FLOAT_OF(Upright, NoSpeedThreshold, 0.2f, 0.0f, 1.0f, 0);
    RegisterInt(section, &self->Upright.OnOffSwitch, "OnOffSwitch", 0, 0, 1, 0);

    REGISTER_SURFACE(Sheep);
    REGISTER_FLOAT_OF(Sheep, StepHeight, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Sheep, CollisionBuffer, 0.02f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Sheep, JumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Sheep, SupportMass, 70.0f, 0.0f, 500.0f, 0);
    REGISTER_FLOAT_OF(Sheep, TrampJumpScale, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Sheep, TrampRoamSpeedLimit, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Sheep, TrampRoamScale, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Sheep, MaxSlopeDeg, 70.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Sheep, SlickSlopeDeg, 50.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Sheep, SurfaceSampleRadius, 0.25f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Sheep, HardFallSpeed, -7.0f, -20.0f, 0.0f, 1);
    REGISTER_FLOAT_OF(Sheep, NoSpeedThreshold, 0.2f, 0.0f, 1.0f, 0);

    REGISTER_SURFACE(Splayed);
    REGISTER_FLOAT_OF(Splayed, StepHeight, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Splayed, CollisionBuffer, 0.02f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Splayed, JumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Splayed, SupportMass, 70.0f, 0.0f, 500.0f, 0);
    REGISTER_FLOAT_OF(Splayed, TrampJumpScale, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Splayed, TrampRoamSpeedLimit, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Splayed, TrampRoamScale, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Splayed, MaxSlopeDeg, 70.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Splayed, SlickSlopeDeg, 50.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Splayed, SurfaceSampleRadius, 0.25f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Splayed, HardFallSpeed, -7.0f, -20.0f, 0.0f, 1);
    REGISTER_FLOAT_OF(Splayed, NoSpeedThreshold, 0.2f, 0.0f, 1.0f, 0);

    REGISTER_SURFACE(Juju);
    REGISTER_FLOAT_OF(Juju, StepHeight, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Juju, CollisionBuffer, 0.02f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Juju, JumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Juju, DoubleJumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Juju, JumpHeights, 6.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Juju, JumpMaxInputTime, 0.2f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Juju, JumpIntervalBoost, 0.9f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Juju, MidAirDashDeltaYSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Juju, MidAirDashDeltaZSpeed, 10.0f, 0.0f, 20.0f, 0);
    REGISTER_FLOAT_OF(Juju, MidAirDashTimeOut, 5.0f, 0.0f, 30.0f, 0);
    REGISTER_FLOAT_OF(Juju, DoubleJumpYVelocityThreshold, -4.0f, -20.0f, 0.0f, 0);
    REGISTER_FLOAT_OF(Juju, SupportMass, 70.0f, 0.0f, 500.0f, 0);
    REGISTER_FLOAT_OF(Juju, TrampJumpScale, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Juju, TrampRoamSpeedLimit, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Juju, TrampRoamScale, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Juju, MaxSlopeDeg, 70.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Juju, SlickSlopeDeg, 50.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Juju, SurfaceSampleRadius, 0.25f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Juju, HardFallSpeed, -7.0f, -20.0f, 0.0f, 1);
    REGISTER_FLOAT_OF(Juju, NoSpeedThreshold, 0.2f, 0.0f, 1.0f, 0);

    REGISTER_SURFACE(Squirrel);
    REGISTER_FLOAT_OF(Squirrel, StepHeight, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, CollisionBuffer, 0.02f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, JumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, JumpHeights, 6.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, JumpMaxInputTime, 0.2f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, JumpIntervalBoost, 0.9f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, SupportMass, 70.0f, 0.0f, 500.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, TrampJumpScale, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, TrampRoamSpeedLimit, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, TrampRoamScale, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, MaxSlopeDeg, 70.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Squirrel, SlickSlopeDeg, 50.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Squirrel, SurfaceSampleRadius, 0.25f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Squirrel, HardFallSpeed, -7.0f, -20.0f, 0.0f, 1);
    REGISTER_FLOAT_OF(Squirrel, NoSpeedThreshold, 0.2f, 0.0f, 1.0f, 0);

    REGISTER_SURFACE(Chickensuit);
    REGISTER_FLOAT_OF(Chickensuit, StepHeight, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, CollisionBuffer, 0.02f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, JumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, JumpHeights, 6.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, JumpMaxInputTime, 0.2f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, JumpIntervalBoost, 0.9f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, SupportMass, 70.0f, 0.0f, 500.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, TrampJumpScale, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, TrampRoamSpeedLimit, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, TrampRoamScale, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, MaxSlopeDeg, 70.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Chickensuit, SlickSlopeDeg, 50.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Chickensuit, SurfaceSampleRadius, 0.25f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Chickensuit, HardFallSpeed, -7.0f, -20.0f, 0.0f, 1);
    REGISTER_FLOAT_OF(Chickensuit, NoSpeedThreshold, 0.2f, 0.0f, 1.0f, 0);

    REGISTER_SURFACE(Bear);
    REGISTER_FLOAT_OF(Bear, StepHeight, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Bear, CollisionBuffer, 0.02f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Bear, JumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Bear, JumpHeights, 6.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Bear, JumpMaxInputTime, 0.2f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Bear, JumpIntervalBoost, 0.9f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Bear, SupportMass, 70.0f, 0.0f, 500.0f, 0);
    REGISTER_FLOAT_OF(Bear, TrampJumpScale, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Bear, TrampRoamSpeedLimit, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Bear, TrampRoamScale, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Bear, MaxSlopeDeg, 70.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Bear, SlickSlopeDeg, 50.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Bear, SurfaceSampleRadius, 0.25f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Bear, HardFallSpeed, -7.0f, -20.0f, 0.0f, 1);
    REGISTER_FLOAT_OF(Bear, NoSpeedThreshold, 0.2f, 0.0f, 1.0f, 0);

    REGISTER_SURFACE(Boar);
    REGISTER_FLOAT_OF(Boar, StepHeight, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Boar, CollisionBuffer, 0.02f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Boar, JumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Boar, JumpHeights, 6.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Boar, JumpMaxInputTime, 0.2f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Boar, JumpIntervalBoost, 0.9f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Boar, SupportMass, 70.0f, 0.0f, 500.0f, 0);
    REGISTER_FLOAT_OF(Boar, TrampJumpScale, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Boar, TrampRoamSpeedLimit, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Boar, TrampRoamScale, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Boar, MaxSlopeDeg, 70.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Boar, SlickSlopeDeg, 50.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Boar, SurfaceSampleRadius, 0.25f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Boar, HardFallSpeed, -7.0f, -20.0f, 0.0f, 1);
    REGISTER_FLOAT_OF(Boar, NoSpeedThreshold, 0.2f, 0.0f, 1.0f, 0);

    REGISTER_SURFACE(Frog);
    REGISTER_FLOAT_OF(Frog, StepHeight, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Frog, CollisionBuffer, 0.02f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Frog, JumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Frog, DoubleJumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Frog, JumpHeights, 6.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Frog, JumpMaxInputTime, 0.2f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Frog, JumpIntervalBoost, 0.9f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Frog, DoubleJumpYVelocityThreshold, -4.0f, -20.0f, 0.0f, 0);
    REGISTER_FLOAT_OF(Frog, SupportMass, 70.0f, 0.0f, 500.0f, 0);
    REGISTER_FLOAT_OF(Frog, TrampJumpScale, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Frog, TrampRoamSpeedLimit, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Frog, TrampRoamScale, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Frog, MaxSlopeDeg, 70.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Frog, SlickSlopeDeg, 50.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Frog, SurfaceSampleRadius, 0.25f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Frog, HardFallSpeed, -10.0f, -20.0f, 0.0f, 1);
    REGISTER_FLOAT_OF(Frog, NoSpeedThreshold, 0.2f, 0.0f, 1.0f, 0);

    REGISTER_SURFACE(Guardian);
    REGISTER_FLOAT_OF(Guardian, StepHeight, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Guardian, CollisionBuffer, 0.02f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Guardian, JumpDeltaSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Guardian, JumpHeights, 6.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(Guardian, JumpMaxInputTime, 0.2f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Guardian, JumpIntervalBoost, 0.9f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Guardian, SupportMass, 70.0f, 0.0f, 500.0f, 0);
    REGISTER_FLOAT_OF(Guardian, TrampJumpScale, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Guardian, TrampRoamSpeedLimit, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT_OF(Guardian, TrampRoamScale, 0.1f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT_OF(Guardian, MaxSlopeDeg, 70.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Guardian, SlickSlopeDeg, 50.0f, 0.0f, 90.0f, 1);
    REGISTER_FLOAT_OF(Guardian, SurfaceSampleRadius, 0.25f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(Guardian, HardFallSpeed, -7.0f, -20.0f, 0.0f, 1);
    REGISTER_FLOAT_OF(Guardian, NoSpeedThreshold, 0.2f, 0.0f, 1.0f, 0);

    REGISTER_FLOAT_OF(StandardAir, TurnTimeConstant, 0.03f, 0.0f, 0.2f, 0);
    REGISTER_FLOAT_OF(StandardAir, TurnDampingFactor, 1.0f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(StandardAir, SpeedTimeConstant, 0.5f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(StandardAir, MaxSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(StandardAir, TargetSpeedBuffer, 1.1f, 1.0f, 2.0f, 0);

    REGISTER_FLOAT_OF(JujuAir, TurnTimeConstant, 0.03f, 0.0f, 0.2f, 0);
    REGISTER_FLOAT_OF(JujuAir, TurnDampingFactor, 1.0f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(JujuAir, SpeedTimeConstant, 0.5f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(JujuAir, MaxSpeed, 0.0f, 5.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(JujuAir, TargetSpeedBuffer, 1.1f, 1.0f, 2.0f, 0);

    REGISTER_FLOAT_OF(SquirrelAir, TurnTimeConstant, 0.03f, 0.0f, 0.2f, 0);
    REGISTER_FLOAT_OF(SquirrelAir, TurnDampingFactor, 1.0f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(SquirrelAir, SpeedTimeConstant, 0.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(SquirrelAir, MaxSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(SquirrelAir, TargetSpeedBuffer, 1.1f, 1.0f, 2.0f, 0);

    REGISTER_FLOAT_OF(bearAir, TurnTimeConstant, 0.03f, 0.0f, 0.2f, 0);
    REGISTER_FLOAT_OF(bearAir, TurnDampingFactor, 1.0f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(bearAir, SpeedTimeConstant, 0.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(bearAir, MaxSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(bearAir, TargetSpeedBuffer, 1.1f, 1.0f, 2.0f, 0);

    REGISTER_FLOAT_OF(ChickenAir, TurnTimeConstant, 0.03f, 0.0f, 0.2f, 0);
    REGISTER_FLOAT_OF(ChickenAir, TurnDampingFactor, 1.0f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT_OF(ChickenAir, SpeedTimeConstant, 0.5f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(ChickenAir, MaxSpeed, 5.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT_OF(ChickenAir, TargetSpeedBuffer, 1.1f, 1.0f, 2.0f, 0);

    REGISTER_FLOAT(JumpLaunchWindow, 0.5f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT(JumpHopWindow, 0.5f, 0.0f, 2.0f, 0);
    REGISTER_FLOAT(JumpVelocityTimeConstant, 0.1f, 0.0f, 5.0f, 0);
    RegisterString(section, self->SlickSurface, "SlickSurface", "", 20, 1);
    self->slickSurfaceId = -1;
    RegisterInt(section, &self->NumSurfaceSamples, "NumSurfaceSamples", 6, 0, 20, 1);
    REGISTER_FLOAT(WallRepelDeltaSpeed, 0.5f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT(MinMidAirDashDescentSpeed, 0.5f, 0.01f, 20.0f, 1);
    REGISTER_FLOAT(LiftTargetStep, 0.16f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT(LiftTargetMin, -0.1f, -1.0f, 0.0f, 0);
    REGISTER_FLOAT(LiftTargetMax, 1.25f, 1.0f, 2.0f, 0);
    REGISTER_FLOAT(LiftTargetReleasedTau, 1.0f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT(LiftTau, 0.1f, 0.0f, 5.0f, 0);
    REGISTER_FLOAT(MinSquirrelDescentSpeed, 0.5f, 0.01f, 20.0f, 1);
    REGISTER_FLOAT(SquirrelGlideDescentSpeed, 0.5f, 0.0f, 3.0f, 0);
    REGISTER_FLOAT(FlapTime, 0.5f, 0.0f, 5.0f, 1);
    REGISTER_FLOAT(SquirrelMaxFlapSpeed, 4.5f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT(SquirrelMaxGlideSpeed, 1.0f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT(SquirrelMinGlideSpeedPercentOfMax, 0.5f, 0.0f, 1.0f, 0);
    REGISTER_FLOAT(MinDescentSpeed, 0.5f, 0.01f, 20.0f, 1);
    REGISTER_FLOAT(ChickenGlideDescentSpeed, 0.5f, 0.0f, 3.0f, 0);
    REGISTER_FLOAT(ChickenMaxFlapSpeed, 4.5f, 0.0f, 10.0f, 0);
    REGISTER_FLOAT(ChickenMaxGlideSpeed, 1.0f, 0.0f, 10.0f, 0);

    self->form = &self->Upright;
}

// Changes the settings in use for walking and jumping, null for Upright.
void AvatarRoamTuning__SetForm(AvatarRoamTuning* self, AvatarRoamForm* form)
{
    if (!form) form = &self->Upright;
    if (form != self->form) {
        self->form = form;
        CEventDispatcher__Send((char*)&gEvents, kEventTuningChanged, 0, 0, 0);
    }
}

// The same for steering in the air, null for StandardAir.
void AvatarRoamTuning__SetAir(AvatarRoamTuning* self, AvatarAirTuning* air)
{
    if (!air) air = &self->StandardAir;
    if (air != self->air) {
        self->air = air;
        CEventDispatcher__Send((char*)&gEvents, kEventTuningChanged, 0, 0, 0);
    }
}

#define RESOLVE_SURFACE(types, name, id) self->id = EnumTable__ResolveName((char*)types, self->name, self->id, 20)

// Looks up the numbers of the surface types by their names.
void AvatarRoamTuning__ResolveSurfaces(AvatarRoamTuning* self)
{
    RESOLVE_SURFACE(gSurfaces, SlickSurface, slickSurfaceId);
    RESOLVE_SURFACE(gAvatarSurfaceTypes, Upright.Surface, Upright.surfaceId);
    RESOLVE_SURFACE(gAvatarSurfaceTypes, Sheep.Surface, Sheep.surfaceId);
    RESOLVE_SURFACE(gAvatarSurfaceTypes, Splayed.Surface, Splayed.surfaceId);
    RESOLVE_SURFACE(gAvatarSurfaceTypes, Juju.Surface, Juju.surfaceId);
    RESOLVE_SURFACE(gAvatarSurfaceTypes, Squirrel.Surface, Squirrel.surfaceId);
    RESOLVE_SURFACE(gAvatarSurfaceTypes, Chickensuit.Surface, Chickensuit.surfaceId);
    RESOLVE_SURFACE(gAvatarSurfaceTypes, Bear.Surface, Bear.surfaceId);
    RESOLVE_SURFACE(gAvatarSurfaceTypes, Boar.Surface, Boar.surfaceId);
    RESOLVE_SURFACE(gAvatarSurfaceTypes, Frog.Surface, Frog.surfaceId);
    RESOLVE_SURFACE(gAvatarSurfaceTypes, Guardian.Surface, Guardian.surfaceId);
}

// The values of the form in use on a surface, with a default for the pairs that are not in the table.
static inline AvatarSurface* Find(AvatarRoamTuning* self, int surface)
{
    return FindAvatarSurface(avatarSurfaces, self->form->surfaceId, surface);
}

float AvatarRoamTuning__GetMaxTurnRate(AvatarRoamTuning* self, int surface)
{
    AvatarSurface* s = Find(self, surface);
    float value;
    if (!s) value = 6.0f;
    else value = s->maxTurnRate;
    return value;
}

float AvatarRoamTuning__GetTurnTimeConstant(AvatarRoamTuning* self, int surface)
{
    AvatarSurface* s = Find(self, surface);
    float value;
    if (!s) value = 0.05f;
    else value = s->turnTimeConstant;
    return value;
}

float AvatarRoamTuning__GetTurnDampingFactor(AvatarRoamTuning* self, int surface)
{
    AvatarSurface* s = Find(self, surface);
    float value;
    if (!s) value = 1.0f;
    else value = s->turnDampingFactor;
    return value;
}

// In the air the value comes from the settings.
float AvatarRoamTuning__GetMaxSpeed(AvatarRoamTuning* self, int surface, int onGround)
{
    if (!onGround) return self->air->MaxSpeed;
    AvatarSurface* s = Find(self, surface);
    if (s) return s->maxSpeed;
    return 5.0f;
}

float AvatarRoamTuning__GetSpeedTimeConstant(AvatarRoamTuning* self, int surface)
{
    AvatarSurface* s = Find(self, surface);
    float value;
    if (!s) value = 1.0f;
    else value = s->speedTimeConstant;
    return value;
}

float AvatarRoamTuning__GetInitialJumpThrust(AvatarRoamTuning* self, int surface)
{
    AvatarSurface* s = Find(self, surface);
    float value;
    if (!s) value = 1.0f;
    else value = s->initialJumpThrust;
    return value;
}

float AvatarRoamTuning__GetEscapeVelocity(AvatarRoamTuning* self, int surface)
{
    AvatarSurface* s = Find(self, surface);
    float value;
    if (!s) value = 1.0f;
    else value = s->escapeVelocity;
    return value;
}

int AvatarRoamTuning__GetFootEffect(AvatarRoamTuning* self, int surface)
{
    AvatarSurface* s = Find(self, surface);
    if (s) return s->footEffectID;
    return 0;
}

void AvatarRoamTuning__GetFriction(AvatarRoamTuning* self, int surface, F32* staticCOF, F32* dynamicCOF)
{
    AvatarSurface* s = Find(self, surface);
    if (s) {
        *staticCOF = s->staticCOF;
        *dynamicCOF = s->dynamicCOF;
    } else {
        float friction = 1.0f;
        *staticCOF = friction;
        *dynamicCOF = friction;
    }
}
}
