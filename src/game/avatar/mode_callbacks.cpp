// The callbacks of the avatar modes and states, one instance per owner class: the handlers of their inputs (FunctorA, and
// FunctorB for the stick) and animation events (EventFunctor), and the values that they compute on demand (LazyValue).
#define OWNS_801859EC
#include "game/functions.h"
#include "game/avatar_modes.h"
#include "game/functor.h"
#include "game/query.h"

template <class T> void FunctorA<T>::Call() { (owner->*fn)(); }

template <class T> void FunctorB<T>::Call() { (owner->*fn)(); }

template <class T> void EventFunctor<T>::Call()
{
    if (owner && fn) (owner->*fn)();
}

// Copy of a value. That of a RayHit leaves out the entity and the contact: the receiver keeps its own.
template <class V> static inline void CopyValue(V& to, const V& from) { to = from; }

static inline void CopyValue(RayHit& to, const RayHit& from)
{
    to.actor = from.actor;
    to.pos = from.pos;
    to.normal = from.normal;
    to.material = from.material;
    to.surface = from.surface;
    to.t = from.t;
    to.pair = from.pair;
    to.hasColor = from.hasColor;
    to.shade = from.shade;
    to.color = from.color;
}

template <class T, class V> void LazyValue<T, V>::Set(const void* v)
{
    valid = 1;
    CopyValue(value, *(const V*)v);
}

template <class T, class V> void LazyValue<T, V>::Get(void* out)
{
    if (!valid) (owner->*fn)();
    CopyValue(*(V*)out, value);
}

// Riding on a creature or in a vehicle.
template void FunctorA<AvatarMountState_36BC58>::Call();

// The water: material, height, surface and current, all computed by AvatarModeSwim::ComputeWater.
template void LazyValue<AvatarModeSwim, Vec3f>::Set(const void*);
template void LazyValue<AvatarModeSwim, Vec3f>::Get(void*);
template void LazyValue<AvatarModeSwim, U32>::Set(const void*);
template void LazyValue<AvatarModeSwim, U32>::Get(void*);
template void LazyValue<AvatarModeSwim, F32>::Set(const void*);
template void LazyValue<AvatarModeSwim, F32>::Get(void*);
template void LazyValue<AvatarModeSwim, S32>::Set(const void*);
template void LazyValue<AvatarModeSwim, S32>::Get(void*);

template void EventFunctor<AvatarSwimSubmerged>::Call();
template void FunctorA<AvatarSwimSubmerged>::Call();
template void FunctorB<AvatarSwimSubmerged>::Call();

template void EventFunctor<AvatarSwimSurface>::Call();
template void FunctorA<AvatarSwimSurface>::Call();
template void FunctorB<AvatarSwimSurface>::Call();

template void LazyValue<AvatarModeUpdraft, AvatarUpdraft>::Set(const void*);
template void LazyValue<AvatarModeUpdraft, AvatarUpdraft>::Get(void*);

template void FunctorA<AvatarUpdraftFan_36C370>::Call();
template void FunctorB<AvatarUpdraftFan_36C370>::Call();

template void FunctorA<AvatarUpdraftFan_36C490>::Call();
template void FunctorB<AvatarUpdraftFan_36C490>::Call();

template void LazyValue<AvatarModeRoam, F32>::Set(const void*);
template void LazyValue<AvatarModeRoam, F32>::Get(void*);
template void LazyValue<AvatarModeRoam, S32>::Set(const void*);
template void LazyValue<AvatarModeRoam, S32>::Get(void*);
template void LazyValue<AvatarModeRoam, RayHit>::Set(const void*);
template void LazyValue<AvatarModeRoam, RayHit>::Get(void*);
template void EventFunctor<AvatarModeRoam>::Call();
template void FunctorA<AvatarModeRoam>::Call();

template void FunctorB<AvatarRoamFlea>::Call();
template void FunctorA<AvatarRoamFlea>::Call();

template void FunctorA<AvatarUpdraftChicken>::Call();
template void FunctorB<AvatarUpdraftChicken>::Call();

template void LazyValue<AvatarRoamChicken, F32>::Set(const void*);
template void LazyValue<AvatarRoamChicken, F32>::Get(void*);
template void FunctorA<AvatarRoamChicken>::Call();
template void FunctorB<AvatarRoamChicken>::Call();

template void FunctorA<AvatarRoamGuardian>::Call();
template void FunctorB<AvatarRoamGuardian>::Call();

template void FunctorA<AvatarRoamFrog>::Call();
template void FunctorB<AvatarRoamFrog>::Call();

template void FunctorA<AvatarRoamBoar>::Call();
template void FunctorB<AvatarRoamBoar>::Call();

template void FunctorA<AvatarRoamBear>::Call();
template void FunctorB<AvatarRoamBear>::Call();

template void FunctorA<AvatarUpdraftSquirrel>::Call();
template void FunctorB<AvatarUpdraftSquirrel>::Call();

template void LazyValue<AvatarRoamSquirrel, F32>::Set(const void*);
template void LazyValue<AvatarRoamSquirrel, F32>::Get(void*);
template void FunctorA<AvatarRoamSquirrel>::Call();
template void FunctorB<AvatarRoamSquirrel>::Call();

template void FunctorA<AvatarRoamTransform>::Call();
template void FunctorB<AvatarRoamTransform>::Call();

template void EventFunctor<AvatarRoamWallSplat>::Call();

template void LazyValue<AvatarRoam_36D4E0, AvatarGoal>::Set(const void*);
template void LazyValue<AvatarRoam_36D4E0, AvatarGoal>::Get(void*);
template void FunctorB<AvatarRoam_36D4E0>::Call();

template void FunctorA<AvatarRoamWeb>::Call();

template void EventFunctor<AvatarInteractState>::Call();
template void FunctorB<AvatarInteractState>::Call();
