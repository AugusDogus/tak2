// Small members of the avatar's modes and states, its script callbacks, and those of the melee weapon and the pickup.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/unit.h"
#include "game/weapons.h"

extern "C" {
void SheepIsOff_state(AvatarRoamSheep* state) asm("SheepIsOff");
}

// Script callback of AvatarRegisterScriptMethod. The functor gets the thread number, which its method ignores.
struct ScriptMethod {
    virtual void Call(int thread);
};

extern "C" UNIT_INLINE void MemberFunctorCallback(ts_Actor* ts, int thread, ScriptMethod* method)
{
    if (method) method->Call(thread);
}

UNIT_INLINE void AvatarIdleMode::End() {}

UNIT_INLINE void AvatarModeZipline::Appear() {}
UNIT_INLINE void AvatarModeZipline::UpdateAppear() {}

// Input handler: the button that stops the avatar on the rope (AvatarRopeState__StartSwing) was released.
extern "C" UNIT_INLINE void AvatarRopeState__StopReleased(AvatarRopeState* self) { self->swinging = 0; }

UNIT_INLINE void AvatarModeRope::Appear() {}
UNIT_INLINE void AvatarModeRope::UpdateAppear() {}

// Script callbacks, registered with the mode or state that they call.
extern "C" UNIT_INLINE void ScriptThunk_RopeLaunch(ts_Actor* ts, int thread, AvatarModeRope* mode) { RopeLaunch(mode); }
extern "C" UNIT_INLINE void ScriptThunk_RopeSwingState(ts_Actor* ts, int thread, AvatarModeRope* mode) { RopeSwingState(mode); }

UNIT_INLINE void AvatarRoamState::AdjustModelMatrix() {}
UNIT_INLINE void AvatarRoamState::FollowSupport() {}
UNIT_INLINE const U32* AvatarRoamState::GetGroundLayers() { return &kLayerAll.v; }

UNIT_INLINE int MeleeWeaponDef::GetKind() { return 0; }

UNIT_INLINE void MeleeWeapon::DetachMissiles(CActor* owner, Weapon* weapon) {}
UNIT_INLINE float MeleeWeapon::GetDamage() { return MeleeWeapon__GetDef(this)->damage; }
UNIT_INLINE float MeleeWeapon::GetForce() { return MeleeWeapon__GetDef(this)->force; }

extern "C" UNIT_INLINE MeleeWeaponDef* MeleeWeapon__GetDef(MeleeWeapon* self) { return (MeleeWeaponDef*)self->def; }

// How much of an item the avatar has.
extern "C" UNIT_INLINE float AvatarInventory__GetAmount(AvatarInventory* self, int item) { return self->slots[item].amount; }

UNIT_INLINE void CPickup::Hide(int hide)
{
    CActor__Hide(this, hide);
    CSimple__UpdateCollisionMask(this);
}

extern "C" UNIT_INLINE void ScriptThunk_MoveSheepToTarget(ts_Actor* ts, int thread, AvatarRoamSheep* state) { MoveSheepToTarget(state); }
extern "C" UNIT_INLINE void ScriptThunk_MoveSheepFromTarget(ts_Actor* ts, int thread, AvatarRoamSheep* state) { MoveSheepFromTarget(state); }
extern "C" UNIT_INLINE void ScriptThunk_SheepIsOn(ts_Actor* ts, int thread, AvatarRoamSheep* state) { SheepIsOn(state); }
extern "C" UNIT_INLINE void ScriptThunk_SheepIsOff(ts_Actor* ts, int thread, AvatarRoamSheep* state) { SheepIsOff_state(state); }
extern "C" UNIT_INLINE void ScriptThunk_SheepWearShrinkDave(ts_Actor* ts, int thread, AvatarRoamSheep* state) { SheepWearShrinkDave(state); }

// Input handlers: button 4 of the input map was pressed, or released. The highest flag says that it is down.
extern "C" UNIT_INLINE void AvatarRoamWeb__ButtonPressed(AvatarRoamWeb* self) { self->flags |= 0x80000000; }
extern "C" UNIT_INLINE void AvatarRoamWeb__ButtonReleased(AvatarRoamWeb* self) { self->flags &= ~0x80000000; }

UNIT_INLINE int AvatarRoamGoTo::AvatarState_v22() { return 1; }

#ifdef WHOLE_UNIT
UNIT_INLINE void AvatarUpdraftState::UpdateAppear() {}
#else       // as a member it would put the vtable of the class into this file
extern "C" UNIT_INLINE void AvatarUpdraftState__AvatarState_v04(AvatarUpdraftState* self) {}
#endif
UNIT_INLINE int AvatarUpdraftSquirrel::AllowsCameraPitch() { return 1; }
UNIT_INLINE int AvatarUpdraftChicken::AllowsCameraPitch() { return 1; }

UNIT_INLINE void AvatarRoamFlea::BeginStep(F32 dt) {}
UNIT_INLINE void AvatarRoamFlea::Step(F32 dt) {}
UNIT_INLINE void AvatarRoamFlea::EndStep(F32 dt) {}
