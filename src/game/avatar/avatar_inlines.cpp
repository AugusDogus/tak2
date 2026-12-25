// Small members of the avatar's modes and states, its script callbacks, and those of the melee weapon and the pickup.
#define OWNS_80182574
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/weapons.h"

extern "C" {
void RopeLaunch_mode(AvatarModeRope* mode) asm("RopeLaunch");
void RopeSwingState_mode(AvatarModeRope* mode) asm("RopeSwingState");
void MoveSheepToTarget_state(AvatarRoamSheep* state) asm("MoveSheepToTarget");
void MoveSheepFromTarget_state(AvatarRoamSheep* state) asm("MoveSheepFromTarget");
void SheepIsOn_state(AvatarRoamSheep* state) asm("SheepIsOn");
void SheepIsOff_state(AvatarRoamSheep* state) asm("SheepIsOff");
void SheepWearShrinkDave_state(AvatarRoamSheep* state) asm("SheepWearShrinkDave");

MeleeWeaponDef* MeleeWeapon__GetDef(MeleeWeapon* self);
}

// Script callback of AvatarRegisterScriptMethod. The functor gets the thread number, which its method ignores.
struct ScriptMethod {
    virtual void Call(int thread);
};

extern "C" void MemberFunctorCallback(ts_Actor* ts, int thread, ScriptMethod* method)
{
    if (method) method->Call(thread);
}

void AvatarMode_36B3A0::End() {}

void AvatarModeZipline::AvatarMode_v04() {}
void AvatarModeZipline::AvatarMode_v05() {}

// Input handler: the button that stops the avatar on the rope (AvatarRopeState__StartSwing) was released.
extern "C" void AvatarRopeState__StopReleased(AvatarRopeState* self) { self->stopped = 0; }

void AvatarModeRope::AvatarMode_v04() {}
void AvatarModeRope::AvatarMode_v05() {}

// Script callbacks, registered with the mode or state that they call.
extern "C" void ScriptThunk_RopeLaunch(ts_Actor* ts, int thread, AvatarModeRope* mode) { RopeLaunch_mode(mode); }
extern "C" void ScriptThunk_RopeSwingState(ts_Actor* ts, int thread, AvatarModeRope* mode) { RopeSwingState_mode(mode); }

void AvatarRoamState::AvatarState_v12() {}
void AvatarRoamState::AvatarState_v13() {}
const U32* AvatarRoamState::AvatarRoamState_v28() { return &kLayerAll.v; }

int MeleeWeaponDef::GetKind() { return 0; }

void MeleeWeapon::DetachMissiles(CActor* owner, Weapon* weapon) {}
float MeleeWeapon::GetDamage() { return MeleeWeapon__GetDef(this)->damage; }
float MeleeWeapon::GetForce() { return MeleeWeapon__GetDef(this)->force; }

extern "C" MeleeWeaponDef* MeleeWeapon__GetDef(MeleeWeapon* self) { return (MeleeWeaponDef*)self->def; }

// How much of an item the avatar has.
extern "C" float AvatarInventory__GetAmount(AvatarInventory* self, int item) { return self->slots[item].amount; }

void CPickup::Actor_v11(int hide)
{
    CActor__Hide(this, hide);
    CSimple__UpdateCollisionMask(this);
}

extern "C" void ScriptThunk_MoveSheepToTarget(ts_Actor* ts, int thread, AvatarRoamSheep* state) { MoveSheepToTarget_state(state); }
extern "C" void ScriptThunk_MoveSheepFromTarget(ts_Actor* ts, int thread, AvatarRoamSheep* state) { MoveSheepFromTarget_state(state); }
extern "C" void ScriptThunk_SheepIsOn(ts_Actor* ts, int thread, AvatarRoamSheep* state) { SheepIsOn_state(state); }
extern "C" void ScriptThunk_SheepIsOff(ts_Actor* ts, int thread, AvatarRoamSheep* state) { SheepIsOff_state(state); }
extern "C" void ScriptThunk_SheepWearShrinkDave(ts_Actor* ts, int thread, AvatarRoamSheep* state) { SheepWearShrinkDave_state(state); }

// Input handlers: button 4 of the input map was pressed, or released. The highest flag says that it is down.
extern "C" void AvatarRoamWeb__ButtonPressed(AvatarRoamWeb* self) { self->flags |= 0x80000000; }
extern "C" void AvatarRoamWeb__ButtonReleased(AvatarRoamWeb* self) { self->flags &= ~0x80000000; }

int AvatarRoam_36D4E0::AvatarState_v22() { return 1; }

// AvatarUpdraftState::AvatarState_v04. As a member it would put the vtable of the class into this file.
extern "C" void AvatarUpdraftState__AvatarState_v04(AvatarUpdraftState* self) {}
int AvatarUpdraftSquirrel::AvatarState_v23() { return 1; }
int AvatarUpdraftChicken::AvatarState_v23() { return 1; }

void AvatarRoamFlea::BeginStep(F32 dt) {}
void AvatarRoamFlea::Step(F32 dt) {}
void AvatarRoamFlea::EndStep(F32 dt) {}
