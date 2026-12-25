// AvatarModeSwim, the avatar in the water: constructor, destructor, start, the constants that follow from the settings, and the
// pitch of the body.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"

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
    swimming = 0;
    Bind(inWater, this, &AvatarModeSwim::ComputeWater);
    avatar->inWater = &inWater;
    Bind(waterHeight, this, &AvatarModeSwim::ComputeWater);
    avatar->waterHeight = &waterHeight;
    Bind(waterPool, this, &AvatarModeSwim::ComputeWater);
    avatar->waterPool = &waterPool;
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

// The body floats like a damped spring. Its constants, and the speeds from which on it is only slowed down (AvatarModeSwim__DragStep).
void AvatarModeSwim::TuningChanged()
{
    spring = tuning.depths->NaturalFrequency * tuning.depths->NaturalFrequency;
    rise = spring * (tuning.depths->BobThreshold - tuning.depths->NeutralSurfaceDepth) /
           (tuning.depths->SurfaceThreshold - tuning.depths->BobThreshold);
    drag = 2.0f * tuning.depths->DampingFactor * tuning.depths->NaturalFrequency;
    forwardDrag = 1.0f / tuning.depths->TimeConstant;
    if (!IsNegligible(tuning.depths->SubmergedLateralDrag, Drag(this))) {
        float speed = drag / tuning.depths->SubmergedLateralDrag;
        dragStopSpeedSq = speed * speed;
    } else {
        dragStopSpeedSq = 3.39e38f;
    }
    float minSq = tuning.limits->MinDragVelocity * tuning.limits->MinDragVelocity;
    if (dragStopSpeedSq < minSq) dragStartSpeedSq = minSq;
    else dragStartSpeedSq = dragStopSpeedSq;
    surface.AvatarSwimSurface::TuningChanged();
    submerged.AvatarSwimSubmerged::TuningChanged();
}

// Puts the avatar where its spine is.
static inline void PlaceBySpine(CAvatar* avatar) { avatar->pos = avatar->spinePos - avatar->spineOffset * avatar->rot; }

// Turns the body to the pitch and the yaw of the avatar. The spine stays where it is.
extern "C" void AvatarModeSwim__SetPitch(AvatarModeSwim* self, float pitch)
{
    self->pitch = pitch;
    self->avatar->rot.SetRotX(pitch);
    self->avatar->rot.RotateY(self->avatar->yaw);
    PlaceBySpine(self->avatar);
    self->avatar->UpdateInstanceMatrix();
}
