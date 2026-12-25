// AvatarModeSwim, the avatar in the water: constructor, destructor, start, the constants that follow from the settings, and the
// pitch of the body.
#define OWNS_8014A7C4
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/offset.h"

extern template struct LazyValue<AvatarModeSwim, S32>;
extern template struct LazyValue<AvatarModeSwim, U32>;
extern template struct LazyValue<AvatarModeSwim, F32>;
extern template struct LazyValue<AvatarModeSwim, Vec3f>;

extern "C" {
extern char lbl_8036BE68[];     // vtable of AvatarModeSwim
AvatarSwimSurface* AvatarSwimSurface__Construct(AvatarSwimSurface* self, CAvatar* avatar, AvatarModeSwim* mode);
}

inline void* operator new(unsigned, void* p) { return p; }

// Constructor. The material of the water has a value type of its own; that it is unsigned is a guess.
extern "C" AvatarModeSwim* AvatarModeSwim__Construct(AvatarModeSwim* self, CAvatar* avatar)
{
    self->avatar = avatar;
    OFF(void*, self, 0x4) = lbl_8036BE68;
    AvatarSwimSurface__Construct(&self->surface, avatar, self);
    AvatarSwimSubmerged__ctor((char*)&self->submerged, (int)avatar, self);
    new (&self->inWater) LazyValue<AvatarModeSwim, S32>;
    new (&self->waterHeight) LazyValue<AvatarModeSwim, F32>;
    new (&self->waterMaterial) LazyValue<AvatarModeSwim, U32>;
    new (&self->waterFlow) LazyValue<AvatarModeSwim, Vec3f>;
    self->unk_560 = 3;
    self->unk_5E0 = 0;
    self->unk_5F4 = 0;
    return self;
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
    AvatarSwimTuning__Register((char*)&tuning, (char*)&avatar->tuning);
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

static inline void PlaceOnFeet(CAvatar* avatar) { avatar->pos = avatar->feet - avatar->feetOffset * avatar->rot; }

// Turns the body to the pitch and the yaw of the avatar. The feet stay where they are.
extern "C" void AvatarModeSwim__SetPitch(AvatarModeSwim* self, float pitch)
{
    self->pitch = pitch;
    self->avatar->rot.SetRotX(pitch);
    self->avatar->rot.RotateY(self->avatar->yaw);
    PlaceOnFeet(self->avatar);
    self->avatar->Actor_v20();
}
