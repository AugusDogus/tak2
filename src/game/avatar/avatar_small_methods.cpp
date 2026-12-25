// The one-line methods of the avatar, its modes and the throne it rides, and the thunks through which scripts call the modes.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/devices.h"
#include "game/surface_pairs.h"
#include "game/unit.h"

// Script functions, with the type of the object they are registered with.
extern "C" {
void Footprint_mode(AvatarModeRoam* mode) asm("Footprint");
}

// ---- On foot ----

extern "C" {
UNIT_INLINE void ScriptThunk_JumpLaunch(ts_Actor* ts, int thread, AvatarModeRoam* mode) { JumpLaunch(mode); }
UNIT_INLINE void ScriptThunk_MidAirDashLaunch(ts_Actor* ts, int thread, AvatarModeRoam* mode) { MidAirDashLaunch(mode); }
UNIT_INLINE void ScriptThunk_VariableHeightJump(ts_Actor* ts, int thread, AvatarModeRoam* mode) { VariableHeightJump(mode, thread); }
UNIT_INLINE void ScriptThunk_Footprint(ts_Actor* ts, int thread, AvatarModeRoam* mode) { Footprint_mode(mode); }
UNIT_INLINE void ScriptThunk_RollParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { RollParticle(mode); }
UNIT_INLINE void ScriptThunk_SlideParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SlideParticle(mode); }
UNIT_INLINE void ScriptThunk_LandParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { LandParticle(mode); }
UNIT_INLINE void ScriptThunk_TestFootprint(ts_Actor* ts, int thread, AvatarModeRoam* mode) { TestFootprint(mode); }
UNIT_INLINE void ScriptThunk_HitTripWire(ts_Actor* ts, int thread, AvatarModeRoam* mode) { HitTripWire(mode); }
UNIT_INLINE void ScriptThunk_SetZVel(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SetZVel(mode); }
UNIT_INLINE void ScriptThunk_SetYVel(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SetYVel(mode); }
}

// ---- In an updraft ----

// The player may pitch the follow camera while the avatar flies.
UNIT_INLINE int AvatarUpdraftFan::AllowsCameraPitch() { return 1; }
UNIT_INLINE int AvatarArenaUpdraft::AllowsCameraPitch() { return 1; }
UNIT_INLINE void AvatarModeUpdraft::Appear() {}

// ---- In the water ----

// Input handlers: the swim button was pressed, or released. swimHeld says that it is down, a stroke then goes on with a kick.
extern "C" UNIT_INLINE void AvatarSwimSubmerged__OnSwimPressed(AvatarSwimSubmerged* self) { self->swimHeld = 1; }
extern "C" UNIT_INLINE void AvatarSwimSubmerged__OnSwimReleased(AvatarSwimSubmerged* self) { self->swimHeld = 0; }

UNIT_INLINE void AvatarModeSwim::Appear() {}
UNIT_INLINE void AvatarModeSwim::UpdateAppear() {}

// ---- On a mount ----

UNIT_INLINE CNutcracker::~CNutcracker() {}
UNIT_INLINE int CNutcracker::Nutcracker_v65() { return 5; }

UNIT_INLINE void AvatarModeMount::Appear() {}
UNIT_INLINE void AvatarModeMount::UpdateAppear() {}

// ---- Scripted interactions ----

UNIT_INLINE void AvatarModeInteract::Appear() {}
UNIT_INLINE void AvatarModeInteract::UpdateAppear() {}

// ---- Mode 1 ----

#ifdef WHOLE_UNIT
UNIT_INLINE void AvatarIdleMode::Place(Vec3f* pos, float heading) {}
#else       // as a member it would put the vtable of the class into this file
extern "C" UNIT_INLINE void AvatarMode1__Place(AvatarIdleMode* self, Vec3f* pos, float heading) {}
#endif
UNIT_INLINE void AvatarIdleMode::Appear() {}
UNIT_INLINE void AvatarIdleMode::UpdateAppear() {}
UNIT_INLINE int AvatarIdleMode::WantsControl() { return active; }
UNIT_INLINE AvatarState* AvatarIdleMode::Continue() { return &state; }

// ---- Floating ----

UNIT_INLINE void AvatarModeFloat::ThinkStep() {}

// Start of a step: the body takes over the place, rotation and velocity of the avatar. AvatarModeFloat__BeforeBodyStart does nothing.
UNIT_INLINE void AvatarModeFloat::BeginStep()
{
    AvatarModeFloat__BeforeBodyStart(this);
    body.Start();
}

// Moves the body. AvatarModeFloat__AfterBodyStep does nothing.
UNIT_INLINE void AvatarModeFloat::Step(float dt)
{
    body.Step(dt);
    AvatarModeFloat__AfterBodyStep(this);
}

UNIT_INLINE void AvatarModeFloat::EndStep() {}
UNIT_INLINE void AvatarModeFloat::AfterSteps() {}

// ---- On a ledge ----

extern "C" {
UNIT_INLINE void ScriptThunk_LedgeGravity(ts_Actor* ts, int thread, AvatarLedgeState* state) { LedgeGravity(state); }
UNIT_INLINE void ScriptThunk_SetLedgeCriteriaGround(ts_Actor* ts, int thread, AvatarLedgeState* state) { SetLedgeCriteriaGround(state); }
}

UNIT_INLINE void AvatarModeLedge::TuningChanged() {}
UNIT_INLINE void AvatarModeLedge::Appear() {}
UNIT_INLINE void AvatarModeLedge::UpdateAppear() {}

// ---- Weapons and surfaces ----

UNIT_INLINE AvatarWeapons::~AvatarWeapons() {}

#ifndef WHOLE_UNIT      // there they are in game/inline/ava_surf.h
// Type name and version of the records in tables\AvaSurf.tbd.
UNIT_INLINE const char* AvatarSurfaceRecord::GetTypeName() { return "AvaSurf"; }
UNIT_INLINE int AvatarSurfaceRecord::GetVersion() { return 1; }
#endif

// ---- On the snowboard ----

extern "C" UNIT_INLINE void ScriptThunk_BoardJumpLaunch(ts_Actor* ts, int thread, AvatarBoardState* state) { BoardJumpLaunch(state); }

UNIT_INLINE void AvatarModeBoard::TuningChanged() {}
UNIT_INLINE AvatarState* AvatarModeBoard::Continue() { return state; }

// ---- The avatar as the rest of the game sees it ----

UNIT_INLINE Vec3f* CAvatar::GetPosition() { return &feet; }
UNIT_INLINE const Vec3f& CAvatar::GetPos() { return CActor::pos; }
UNIT_INLINE void* CAvatar::GetShape() { return GetBox(); }
UNIT_INLINE const Vec3f& CAvatar::GetVel() { return vel; }
UNIT_INLINE CActor* CAvatar::GetActor() { return this; }
UNIT_INLINE void* CAvatar::GetBox() { return &box; }
UNIT_INLINE CollisionVolumeSet* CAvatar::GetVolumes() { return GetActiveVolumes(); }

// Collides with the volumes on the bones instead of the box.
UNIT_INLINE void CAvatar::SetUseVolumes(int use)
{
    useVolumes = use;
    if (use) selectShape = 1;
    else selectShape = use;
}
