// Members of templates that were compiled for one type each: the functors with which the avatar states are called
// back, and the destructor of a list of actors.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/offset.h"
#include "game/pool.h"
#include "game/unit.h"

extern "C" {
extern const char PooledArray_CActor__vtable[];   // vtable of PooledArray<CActor*>
extern char PooledObject__vtable[];         // vtable of PooledObject
}

#ifndef WHOLE_UNIT      // there they are in game/inline/functor.h
extern template struct FunctorA<AvatarInteractState>;
extern template struct FunctorA<AvatarRoamBoomDust>;
extern template struct FunctorA<AvatarRoamSheep>;
extern template struct FunctorA<AvatarRoamStandard>;
extern template struct FunctorA<AvatarRopeState>;
extern template struct FunctorB<AvatarRopeState>;
extern template struct FunctorA<AvatarZiplineState>;
extern template struct FunctorB<AvatarZiplineState>;
extern template struct EventFunctor<AvatarTuning>;

template <> void FunctorA<AvatarInteractState>::Call() { (owner->*fn)(); }
template <> void FunctorA<AvatarRoamBoomDust>::Call() { (owner->*fn)(); }
template <> void FunctorA<AvatarRoamSheep>::Call() { (owner->*fn)(); }
template <> void FunctorA<AvatarRoamStandard>::Call() { (owner->*fn)(); }
template <> void FunctorB<AvatarRopeState>::Call() { (owner->*fn)(); }
template <> void FunctorA<AvatarRopeState>::Call() { (owner->*fn)(); }
template <> void FunctorB<AvatarZiplineState>::Call() { (owner->*fn)(); }
template <> void FunctorA<AvatarZiplineState>::Call() { (owner->*fn)(); }

template <> void EventFunctor<AvatarTuning>::Call()
{
    if (owner && fn) (owner->*fn)();
}
#endif

// Destructor of PooledArray<CActor*>. The elements are freed only when they are on the heap.
extern "C" UNIT_INLINE void PooledArray_CActor__dtor(PooledArray<CActor*>* self, int flags)
{
    OFF(const void*, self, 0x10) = PooledArray_CActor__vtable;
    if (!self->pool && self->data) delete[] self->data;
    OFF(const void*, self, 0x10) = PooledObject__vtable;
    if (flags & 1) ::operator delete(self);
}
