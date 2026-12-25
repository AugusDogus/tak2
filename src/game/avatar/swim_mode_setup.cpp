// AvatarModeSwim, the avatar in the water: constructor, destructor, start, the constants that follow from the settings, and the
// pitch of the body.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"

#ifndef WHOLE_UNIT
extern template struct LazyValue<AvatarModeSwim, S32>;
#ifndef WHOLE_UNIT
extern template struct LazyValue<AvatarModeSwim, U32>;
extern template struct LazyValue<AvatarModeSwim, F32>;
#endif
extern template struct LazyValue<AvatarModeSwim, Vec3f>;
#endif

AvatarModeSwim::AvatarModeSwim(CAvatar* avatar) : AvatarMode(avatar), surface(avatar, this), submerged(avatar, this)
{
    buoyancy = 3;      // SWIM_FREE, see swim_mode.cpp
    unk_5E0 = 0;
    unk_5F4 = 0;
}

AvatarModeSwim::~AvatarModeSwim() {}

// LazyValue::Init with the stores the other way round.
template <class V> static inline void Bind(LazyValue<AvatarModeSwim, V>& value, AvatarModeSwim* mode, void (AvatarModeSwim::*method)())
{
    value.owner = mode;
    value.fn = method;
}

// One method computes all four values of the water.
void AvatarModeSwim::Init()
{
    diving = 0;
    Bind(inWater, this, &AvatarModeSwim::ComputeWater);
    avatar->inWater = &inWater;
    Bind(waterHeight, this, &AvatarModeSwim::ComputeWater);
    avatar->waterHeight = &waterHeight;
    Bind(waterMaterial, this, &AvatarModeSwim::ComputeWater);
    avatar->waterMaterial = &waterMaterial;
    Bind(waterFlow, this, &AvatarModeSwim::ComputeWater);
    avatar->waterFlow = &waterFlow;
    AvatarSwimTuning__Register(&tuning, &avatar->tuning);
    depth = 3.0f;
    surface.AvatarSwimSurface::Init();
    submerged.AvatarSwimSubmerged::Init();
}

// IsZero of math/vec.h with the second value by reference.
static inline bool IsNegligible(float f, const float& ref)
{
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
static inline float Drag(const AvatarModeSwim* self) { return self->drag; }

// The body floats like a damped spring. Its constants, and the speeds below which it does not move.
void AvatarModeSwim::TuningChanged()
{
    spring = tuning.depths->NaturalFrequency * tuning.depths->NaturalFrequency;
    rise = spring * (tuning.depths->BobThreshold - tuning.depths->NeutralSurfaceDepth) /
           (tuning.depths->SurfaceThreshold - tuning.depths->BobThreshold);
    drag = 2.0f * tuning.depths->DampingFactor * tuning.depths->NaturalFrequency;
    forwardDrag = 1.0f / tuning.depths->TimeConstant;
    if (!IsNegligible(tuning.depths->SubmergedLateralDrag, Drag(this))) {
        float speed = drag / tuning.depths->SubmergedLateralDrag;
        stopSpeedSq = speed * speed;
    } else {
        stopSpeedSq = 3.39e38f;
    }
    float minSq = tuning.limits->MinDragVelocity * tuning.limits->MinDragVelocity;
    if (stopSpeedSq < minSq) minSpeedSq = minSq;
    else minSpeedSq = stopSpeedSq;
    surface.AvatarSwimSurface::TuningChanged();
    submerged.AvatarSwimSubmerged::TuningChanged();
}

// Puts the avatar where its feet are.
static inline void PlaceAtFeet(CAvatar* avatar) { avatar->pos = avatar->feet - avatar->feetOffset * avatar->rot; }

// Turns the body to the pitch and the yaw of the avatar. The feet stay where they are.
extern "C" void AvatarModeSwim__SetPitch(AvatarModeSwim* self, float pitch)
{
    self->pitch = pitch;
    self->avatar->rot.SetRotX(pitch);
    self->avatar->rot.RotateY(self->avatar->yaw);
    PlaceAtFeet(self->avatar);
    self->avatar->UpdateInstanceMatrix();
}
