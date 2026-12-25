// Callbacks of the avatar's modes and states: event handlers, input handlers and values computed on demand, each for its owner class.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/functor.h"
#include "game/query.h"
#include "game/surface_pairs.h"
#include "game/unit.h"

#ifndef WHOLE_UNIT      // there they are in game/inline/functor.h
// Stores a value, which is then valid.
template <class T, class V> static inline void SetValue(LazyValue<T, V>* self, const void* v) {
    self->valid = 1;
    self->value = *(const V*)v;
}

// Gets the value; without a valid one the owner computes it first.
template <class T, class V> static inline void GetValue(LazyValue<T, V>* self, void* out) {
    if (!self->valid) (self->owner->*self->fn)();
    *(V*)out = self->value;
}

template <> void LazyValue<CAvatar, CActor*>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<CAvatar, CActor*>::Get(void* out) { GetValue(this, out); }

template <> void EventFunctor<AvatarBoardState>::Call() {
    if (owner && fn) (owner->*fn)();
}
template <> void FunctorA<AvatarBoardState>::Call() { (owner->*fn)(); }
template <> void FunctorB<AvatarBoardState>::Call() { (owner->*fn)(); }
#endif

// Slots 3 (Load) and 7 (GetCell) of the editor side of the table of avatar surfaces.
extern "C" UNIT_INLINE int AvatarSurfaceTable__Load(RecordTable<AvatarSurface>* self, char* name) { return AvatarSurfaceGrid__Load(self, name); }

extern "C" UNIT_INLINE AvatarSurface* AvatarSurfaceTable__GetCell(RecordTable<AvatarSurface>* self, int row, int column) {
    return &self->cells[row * self->columnCount + column];
}

#ifndef WHOLE_UNIT
template <> void EventFunctor<AvatarWeapons>::Call() {
    if (owner && fn) (owner->*fn)();
}

template <> void FunctorA<AvatarLedgeState>::Call() { (owner->*fn)(); }
template <> void FunctorB<AvatarLedgeState>::Call() { (owner->*fn)(); }

template <> void LazyValue<AvatarModeFloat, F32>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<AvatarModeFloat, F32>::Get(void* out) { GetValue(this, out); }

template <> void LazyValue<AvatarModeFloat, RayHit>::Set(const void* v) {
    valid = 1;
    value = *(const RayHit*)v;
}
template <> void LazyValue<AvatarModeFloat, RayHit>::Get(void* out) {
    if (!valid) (owner->*fn)();
    *(RayHit*)out = value;
}

template <> void FunctorA<AvatarFloatKayakState>::Call() { (owner->*fn)(); }
template <> void FunctorB<AvatarFloatKayakState>::Call() { (owner->*fn)(); }

template <> void LazyValue<AvatarModeMount, void*>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<AvatarModeMount, void*>::Get(void* out) { GetValue(this, out); }

template <> void LazyValue<AvatarModeMount, CActor*>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<AvatarModeMount, CActor*>::Get(void* out) { GetValue(this, out); }

template <> void FunctorA<AvatarThroneState>::Call() { (owner->*fn)(); }

template <> void LazyValue<AvatarThroneState, S32>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<AvatarThroneState, S32>::Get(void* out) { GetValue(this, out); }

template <> void FunctorA<AvatarCannonState>::Call() { (owner->*fn)(); }

template <> void LazyValue<AvatarCannonState, S32>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<AvatarCannonState, S32>::Get(void* out) { GetValue(this, out); }

template <> void FunctorB<AvatarRideState>::Call() { (owner->*fn)(); }
#endif
