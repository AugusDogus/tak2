// The setters of Wheel, and the entry points that construct and destroy the global objects of the game manager.
#include "game/functions.h"
#include "game/unit.h"
#include "game/vehicle.h"

// Puts the wheel in the air, at rest and without a surface.
extern "C" UNIT_INLINE void Wheel__Reset(Wheel* self)
{
    self->state = kWheelInAirMask;
    self->spinSpeed = 0.0f;
    self->spinAngle = 0.0f;
    self->spinning = 0;
    self->ground = 0;
    self->groundActor = 0;
    self->hitGround = 0;
    self->hitActor = 0;
    self->unk_23C = 0;
    for (int i = 0; i < 100; i++) self->history[i].unk_0C = 0;
    self->material = -1;
}

// Sets how hard the wheel brakes, from 0 (the least torque) to 1 (the most).
extern "C" UNIT_INLINE void Wheel__SetBrake(Wheel* self, float brake)
{
    if (brake < 0.0f) brake = 0.0f;
    if (brake > 1.0f) brake = 1.0f;
    float torque = brake * self->staticBrakeTorqueRange + self->minStaticBrakeTorque;
    self->staticBrakeTorque = torque;
    self->dynamicBrakeTorque = self->dynamicBrakeRatio * torque;
}

extern "C" UNIT_INLINE void Wheel__SetHoldAnyTorque(Wheel* self, int on) { self->unk_0A4 = on; }
extern "C" UNIT_INLINE void Wheel__SetRollAnyForce(Wheel* self, int on) { self->unk_0A8 = on; }
extern "C" UNIT_INLINE void Wheel__SetNeverSlide(Wheel* self, int on) { self->unk_0AC = on; }

// The first two values are along the suspension, the next two across it. A negative clamp stands for none.
extern "C" UNIT_INLINE void Wheel__SetSuspension(Wheel* self, float stiffness, float damping, float sliderStiffness, float sliderDamping, float clamp)
{
    self->SetSuspension(stiffness, damping, sliderStiffness, sliderDamping, clamp);
}

extern "C" UNIT_INLINE void Wheel__SetDrive(Wheel* self, float radius, float inertia, int tread, float internalDamping)
{
    self->tread = tread;
    self->radius = radius;
    self->internalDamping = internalDamping;
    self->invInertia = 1.0f / inertia;
}

// Sets the static brake torque without and with full braking, and the dynamic torque at full braking.
// keepBrake: the wheel goes on braking as hard as before, on the new scale.
extern "C" UNIT_INLINE void Wheel__SetBrakeTorques(Wheel* self, int keepBrake, float minStatic, float maxStatic, float maxDynamic)
{
    float brake;
    if (keepBrake) brake = (self->staticBrakeTorque - self->minStaticBrakeTorque) / self->staticBrakeTorqueRange;
    self->minStaticBrakeTorque = minStatic;
    self->staticBrakeTorqueRange = maxStatic - minStatic;
    self->dynamicBrakeRatio = maxDynamic / maxStatic;
    if (keepBrake) {
        if (brake < 0.0f) brake = 0.0f;
        if (brake > 1.0f) brake = 1.0f;
        self->staticBrakeTorque = brake * self->staticBrakeTorqueRange + self->minStaticBrakeTorque;
        self->dynamicBrakeTorque = self->dynamicBrakeRatio * self->staticBrakeTorque;
    }
}

// The bottom of the travel is at least the rest length.
extern "C" UNIT_INLINE void Wheel__SetTravel(Wheel* self, float rest, float top, float bottom) { self->SetTravel(rest, top, bottom); }

#ifndef WHOLE_UNIT      // there the compiler writes them
// Constructs the global objects, called at the start of the program.
extern "C" void GlobalCtor__GameMgrAndLayers() { StaticInit__GameMgrAndLayers(1, 0xFFFF); }

// Destroys them at its end.
extern "C" void GlobalDtor__GameMgrAndLayers() { StaticInit__GameMgrAndLayers(0, 0xFFFF); }
#endif
