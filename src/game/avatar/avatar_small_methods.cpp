// The one-line methods of the avatar, its modes and the throne it rides, and the thunks through which scripts call the modes.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/devices.h"
#include "game/surface_pairs.h"
#include "game/inline/ava_surf.h"

#ifndef WHOLE_UNIT       // there they are inline in the headers
// Script functions, with the type of the object they are registered with.
extern "C" {
void Footprint_mode(AvatarModeRoam* mode) asm("Footprint");
}

// ---- On foot ----

extern "C" {
void ScriptThunk_JumpLaunch(ts_Actor* ts, int thread, AvatarModeRoam* mode) { JumpLaunch(mode); }
void ScriptThunk_MidAirDashLaunch(ts_Actor* ts, int thread, AvatarModeRoam* mode) { MidAirDashLaunch(mode); }
void ScriptThunk_VariableHeightJump(ts_Actor* ts, int thread, AvatarModeRoam* mode) { VariableHeightJump(mode, thread); }
void ScriptThunk_Footprint(ts_Actor* ts, int thread, AvatarModeRoam* mode) { Footprint_mode(mode); }
void ScriptThunk_RollParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { RollParticle(mode); }
void ScriptThunk_SlideParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SlideParticle(mode); }
void ScriptThunk_LandParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { LandParticle(mode); }
void ScriptThunk_TestFootprint(ts_Actor* ts, int thread, AvatarModeRoam* mode) { TestFootprint(mode); }
void ScriptThunk_HitTripWire(ts_Actor* ts, int thread, AvatarModeRoam* mode) { HitTripWire(mode); }
void ScriptThunk_SetZVel(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SetZVel(mode); }
void ScriptThunk_SetYVel(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SetYVel(mode); }
}

// ---- In an updraft ----

// The player may pitch the follow camera while the avatar flies.
int AvatarUpdraftFan::AllowsCameraPitch() { return 1; }
int AvatarArenaUpdraft::AllowsCameraPitch() { return 1; }
void AvatarModeUpdraft::Appear() {}

// ---- In the water ----

// Input handlers: the swim button was pressed, or released. swimHeld says that it is down, a stroke then goes on with a kick.
extern "C" void AvatarSwimSubmerged__OnSwimPressed(AvatarSwimSubmerged* self) { self->swimHeld = 1; }
extern "C" void AvatarSwimSubmerged__OnSwimReleased(AvatarSwimSubmerged* self) { self->swimHeld = 0; }

void AvatarModeSwim::Appear() {}
void AvatarModeSwim::UpdateAppear() {}

// ---- On a mount ----

CNutcracker::~CNutcracker() {}
int CNutcracker::Nutcracker_v65() { return 5; }

void AvatarModeMount::Appear() {}
void AvatarModeMount::UpdateAppear() {}

// ---- Scripted interactions ----

void AvatarModeInteract::Appear() {}
void AvatarModeInteract::UpdateAppear() {}

// ---- Mode 1 ----

#ifdef WHOLE_UNIT
void AvatarIdleMode::Place(Vec3f* pos, float heading) {}
#else       // as a member it would put the vtable of the class into this file
extern "C" void AvatarMode1__Place(AvatarIdleMode* self, Vec3f* pos, float heading) {}
#endif
void AvatarIdleMode::Appear() {}
void AvatarIdleMode::UpdateAppear() {}
int AvatarIdleMode::WantsControl() { return active; }
AvatarState* AvatarIdleMode::Continue() { return &state; }

// ---- Floating ----

void AvatarModeFloat::ThinkStep() {}

// Start of a step: the body takes over the place, rotation and velocity of the avatar. AvatarModeFloat__BeforeBodyStart does nothing.
void AvatarModeFloat::BeginStep()
{
    AvatarModeFloat__BeforeBodyStart(this);
    body.Start();
}

// Moves the body. AvatarModeFloat__AfterBodyStep does nothing.
void AvatarModeFloat::Step(float dt)
{
    body.Step(dt);
    AvatarModeFloat__AfterBodyStep(this);
}

void AvatarModeFloat::EndStep() {}
void AvatarModeFloat::AfterSteps() {}

// ---- On a ledge ----

extern "C" {
void ScriptThunk_LedgeGravity(ts_Actor* ts, int thread, AvatarLedgeState* state) { LedgeGravity(state); }
void ScriptThunk_SetLedgeCriteriaGround(ts_Actor* ts, int thread, AvatarLedgeState* state) { SetLedgeCriteriaGround(state); }
}

void AvatarModeLedge::TuningChanged() {}
void AvatarModeLedge::Appear() {}
void AvatarModeLedge::UpdateAppear() {}

// ---- Weapons and surfaces ----

AvatarWeapons::~AvatarWeapons() {}

// Type name and version of the records in tables\AvaSurf.tbd.
const char* AvatarSurfaceRecord::GetTypeName() { return AvatarSurfaceTypeName(); }
int AvatarSurfaceRecord::GetVersion() { return 1; }

// ---- On the snowboard ----

extern "C" void ScriptThunk_BoardJumpLaunch(ts_Actor* ts, int thread, AvatarBoardState* state) { BoardJumpLaunch(state); }

void AvatarModeBoard::TuningChanged() {}
AvatarState* AvatarModeBoard::Continue() { return state; }

// ---- The avatar as the rest of the game sees it ----

Vec3f* CAvatar::GetPosition() { return &feet; }
const Vec3f& CAvatar::GetPos() { return CActor::pos; }
void* CAvatar::GetShape() { return GetBox(); }
const Vec3f& CAvatar::GetVel() { return vel; }
CActor* CAvatar::GetActor() { return this; }
void* CAvatar::GetBox() { return &box; }
CollisionVolumeSet* CAvatar::GetVolumes() { return GetActiveVolumes(); }

// Collides with the volumes on the bones instead of the box.
void CAvatar::SetUseVolumes(int use)
{
    useVolumes = use;
    if (use) selectShape = 1;
    else selectShape = use;
}
#endif
