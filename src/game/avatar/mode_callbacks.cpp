// The callbacks of the avatar modes and states, one instance per owner class: the handlers of their inputs (FunctorA, and
// FunctorB for the stick) and animation events (EventFunctor), and the values that they compute on demand (LazyValue).
#include "game/functions.h"
#include "game/avatar_modes.h"
#include "game/functor.h"
#include "game/query.h"

#ifndef WHOLE_UNIT      // there they are in game/inline/functor.h
template <class T> void FunctorA<T>::Call() { (owner->*fn)(); }

template <class T> void FunctorB<T>::Call() { (owner->*fn)(); }

template <class T> void EventFunctor<T>::Call()
{
    if (owner && fn) (owner->*fn)();
}

template <class T, class V> void LazyValue<T, V>::Set(const void* v)
{
    valid = 1;
    value = *(const V*)v;
}

template <class T, class V> void LazyValue<T, V>::Get(void* out)
{
    if (!valid) (owner->*fn)();
    *(V*)out = value;
}

// Riding on a creature or in a vehicle.
template void FunctorA<AvatarRideState>::Call();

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

template void FunctorA<AvatarArenaUpdraft>::Call();
template void FunctorB<AvatarArenaUpdraft>::Call();

template void FunctorA<AvatarUpdraftFan>::Call();
template void FunctorB<AvatarUpdraftFan>::Call();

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

template void LazyValue<AvatarRoamGoTo, AvatarGoal>::Set(const void*);
template void LazyValue<AvatarRoamGoTo, AvatarGoal>::Get(void*);
template void FunctorB<AvatarRoamGoTo>::Call();

template void FunctorA<AvatarRoamWeb>::Call();

template void EventFunctor<AvatarInteractState>::Call();
template void FunctorB<AvatarInteractState>::Call();
#endif
