// Callbacks of the avatar's modes and states: event handlers, input handlers and values computed on demand, each for its owner class.
#define OWNS_80184200
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/functor.h"
#include "game/query.h"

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

// Copies a hit without its entity and contact.
static inline void CopyHit(RayHit& to, const RayHit& from) {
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

template <> void LazyValue<CAvatar, CActor*>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<CAvatar, CActor*>::Get(void* out) { GetValue(this, out); }

template <> void EventFunctor<AvatarBoardState>::Call() {
    if (owner && fn) (owner->*fn)();
}
template <> void FunctorA<AvatarBoardState>::Call() { (owner->*fn)(); }
template <> void FunctorB<AvatarBoardState>::Call() { (owner->*fn)(); }

// Slots 3 (Load) and 7 (GetCell) of the editor side of the table of avatar surfaces.
extern "C" int AvatarSurfaceTable__Load(RecordTable<AvatarSurface>* self, char* name) { return AvatarSurfaceGrid__Load(self, name); }

extern "C" AvatarSurface* AvatarSurfaceTable__GetCell(RecordTable<AvatarSurface>* self, int row, int column) {
    return &self->cells[row * self->columnCount + column];
}

template <> void EventFunctor<AvatarWeapons>::Call() {
    if (owner && fn) (owner->*fn)();
}

template <> void FunctorA<AvatarLedgeState>::Call() { (owner->*fn)(); }
template <> void FunctorB<AvatarLedgeState>::Call() { (owner->*fn)(); }

template <> void LazyValue<AvatarModeFloat, F32>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<AvatarModeFloat, F32>::Get(void* out) { GetValue(this, out); }

template <> void LazyValue<AvatarModeFloat, RayHit>::Set(const void* v) {
    valid = 1;
    CopyHit(value, *(const RayHit*)v);
}
template <> void LazyValue<AvatarModeFloat, RayHit>::Get(void* out) {
    if (!valid) (owner->*fn)();
    CopyHit(*(RayHit*)out, value);
}

template <> void FunctorA<AvatarFloatKayakState>::Call() { (owner->*fn)(); }
template <> void FunctorB<AvatarFloatKayakState>::Call() { (owner->*fn)(); }

template <> void LazyValue<AvatarModeMount, void*>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<AvatarModeMount, void*>::Get(void* out) { GetValue(this, out); }

template <> void LazyValue<AvatarModeMount, CActor*>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<AvatarModeMount, CActor*>::Get(void* out) { GetValue(this, out); }

template <> void FunctorA<AvatarMountState_36B560>::Call() { (owner->*fn)(); }

template <> void LazyValue<AvatarMountState_36B560, S32>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<AvatarMountState_36B560, S32>::Get(void* out) { GetValue(this, out); }

template <> void FunctorA<AvatarMountState_36BA40>::Call() { (owner->*fn)(); }

template <> void LazyValue<AvatarMountState_36BA40, S32>::Set(const void* v) { SetValue(this, v); }
template <> void LazyValue<AvatarMountState_36BA40, S32>::Get(void* out) { GetValue(this, out); }

template <> void FunctorB<AvatarMountState_36BC58>::Call() { (owner->*fn)(); }
