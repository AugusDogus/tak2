// The one-line methods of the avatar, its modes and the throne it rides, and the thunks through which scripts call the modes.
#define OWNS_801827C4
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/devices.h"

typedef SurfaceRecordOf<AvatarSurface> AvatarSurfaceRecord;

// Script functions, with the type of the object they are registered with.
extern "C" {
void JumpLaunch_mode(AvatarModeRoam* mode) asm("JumpLaunch");
void MidAirDashLaunch_mode(AvatarModeRoam* mode) asm("MidAirDashLaunch");
void VariableHeightJump_mode(AvatarModeRoam* mode, int thread) asm("VariableHeightJump");
void Footprint_mode(AvatarModeRoam* mode) asm("Footprint");
void RollParticle_mode(AvatarModeRoam* mode) asm("RollParticle");
void SlideParticle_mode(AvatarModeRoam* mode) asm("SlideParticle");
void LandParticle_mode(AvatarModeRoam* mode) asm("LandParticle");
void TestFootprint_mode(AvatarModeRoam* mode) asm("TestFootprint");
void HitTripWire_mode(AvatarModeRoam* mode) asm("HitTripWire");
void SetZVel_mode(AvatarModeRoam* mode) asm("SetZVel");
void SetYVel_mode(AvatarModeRoam* mode) asm("SetYVel");
void LedgeGravity_state(AvatarLedgeState* state) asm("LedgeGravity");
void SetLedgeCriteriaGround_state(AvatarLedgeState* state) asm("SetLedgeCriteriaGround");
void BoardJumpLaunch_state(AvatarBoardState* state) asm("BoardJumpLaunch");
}

// ---- On foot ----

extern "C" {
void ScriptThunk_JumpLaunch(ts_Actor* ts, int thread, AvatarModeRoam* mode) { JumpLaunch_mode(mode); }
void ScriptThunk_MidAirDashLaunch(ts_Actor* ts, int thread, AvatarModeRoam* mode) { MidAirDashLaunch_mode(mode); }
void ScriptThunk_VariableHeightJump(ts_Actor* ts, int thread, AvatarModeRoam* mode) { VariableHeightJump_mode(mode, thread); }
void ScriptThunk_Footprint(ts_Actor* ts, int thread, AvatarModeRoam* mode) { Footprint_mode(mode); }
void ScriptThunk_RollParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { RollParticle_mode(mode); }
void ScriptThunk_SlideParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SlideParticle_mode(mode); }
void ScriptThunk_LandParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { LandParticle_mode(mode); }
void ScriptThunk_TestFootprint(ts_Actor* ts, int thread, AvatarModeRoam* mode) { TestFootprint_mode(mode); }
void ScriptThunk_HitTripWire(ts_Actor* ts, int thread, AvatarModeRoam* mode) { HitTripWire_mode(mode); }
void ScriptThunk_SetZVel(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SetZVel_mode(mode); }
void ScriptThunk_SetYVel(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SetYVel_mode(mode); }
}

// ---- In an updraft ----

// The player may pitch the follow camera while the avatar flies.
int AvatarUpdraftFan_36C490::AvatarState_v23() { return 1; }
int AvatarUpdraftFan_36C370::AvatarState_v23() { return 1; }
void AvatarModeUpdraft::AvatarMode_v04() {}

// ---- In the water ----

// Input handlers: the swim button was pressed, or released. unk_1A8 says that it is down, a stroke then goes on with a kick.
extern "C" void AvatarSwimSubmerged__OnSwimPressed(AvatarSwimSubmerged* self) { self->unk_1A8 = 1; }
extern "C" void AvatarSwimSubmerged__OnSwimReleased(AvatarSwimSubmerged* self) { self->unk_1A8 = 0; }

void AvatarModeSwim::AvatarMode_v04() {}
void AvatarModeSwim::AvatarMode_v05() {}

// ---- On a mount ----

CNutcracker::~CNutcracker() {}
int CNutcracker::Nutcracker_v65() { return 5; }

void AvatarModeMount::AvatarMode_v04() {}
void AvatarModeMount::AvatarMode_v05() {}

// ---- Scripted interactions ----

void AvatarModeInteract::AvatarMode_v04() {}
void AvatarModeInteract::AvatarMode_v05() {}

// ---- Mode 1 ----

// Place, extern "C" because a member here would emit the vtable of the class.
extern "C" void fn_801829F0(AvatarMode_36B3A0* self, Vec3f* pos, float heading) {}
void AvatarMode_36B3A0::AvatarMode_v04() {}
void AvatarMode_36B3A0::AvatarMode_v05() {}
int AvatarMode_36B3A0::WantsControl() { return active; }
AvatarState* AvatarMode_36B3A0::Continue() { return &state; }

// ---- Floating ----

void AvatarModeFloat::AvatarModeFloat_v14() {}

// Start of a step: the body takes over the place, rotation and velocity of the avatar. fn_80167060 does nothing.
void AvatarModeFloat::AvatarModeFloat_v15()
{
    fn_80167060(this);
    body.Start();
}

// Moves the body. fn_80166E80 does nothing.
void AvatarModeFloat::AvatarModeFloat_v16(float dt)
{
    body.Step(dt);
    fn_80166E80((char*)this);
}

void AvatarModeFloat::AvatarModeFloat_v17() {}
void AvatarModeFloat::AvatarModeFloat_v18() {}

// ---- On a ledge ----

extern "C" {
void ScriptThunk_LedgeGravity(ts_Actor* ts, int thread, AvatarLedgeState* state) { LedgeGravity_state(state); }
void ScriptThunk_SetLedgeCriteriaGround(ts_Actor* ts, int thread, AvatarLedgeState* state) { SetLedgeCriteriaGround_state(state); }
}

void AvatarModeLedge::TuningChanged() {}
void AvatarModeLedge::AvatarMode_v04() {}
void AvatarModeLedge::AvatarMode_v05() {}

// ---- Weapons and surfaces ----

AvatarWeapons::~AvatarWeapons() {}

// Type name and version of the records in tables\AvaSurf.tbd.
extern "C" const char* AvaSurf__GetTypeName(AvatarSurfaceRecord* self) { return "AvaSurf"; }
extern "C" int AvaSurf__GetVersion(AvatarSurfaceRecord* self) { return 1; }

// ---- On the snowboard ----

extern "C" void ScriptThunk_BoardJumpLaunch(ts_Actor* ts, int thread, AvatarBoardState* state) { BoardJumpLaunch_state(state); }

void AvatarModeBoard::TuningChanged() {}
AvatarState* AvatarModeBoard::Continue() { return state; }

// ---- The avatar as the rest of the game sees it ----

Vec3f* CAvatar::Actor_v10() { return &feet; }
const Vec3f& CAvatar::GetPos() { return CActor::pos; }
void* CAvatar::GetShape() { return ActorInterface_v14(); }
const Vec3f& CAvatar::GetVel() { return vel; }
CActor* CAvatar::ActorInterface_v05() { return this; }
void* CAvatar::ActorInterface_v14() { return &box; }
CollisionVolumeSet* CAvatar::ActorInterface_v16() { return Protagonist_v36(); }

// Collides with the volumes on the bones instead of the box.
void CAvatar::Protagonist_v37(int use)
{
    useVolumes = use;
    if (use) selectShape = 1;
    else selectShape = use;
}
