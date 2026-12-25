#ifndef GAME_INLINE_FUNCTOR_H
#define GAME_INLINE_FUNCTOR_H
// A file that includes this has the vtables of the functors that it makes. Without it, declare them `extern template`.
#include "game/avatar_modes.h"
#include "game/functor.h"
#include "game/lazy_value.h"

template <class T> inline void FunctorA<T>::Call() { (owner->*fn)(); }
template <class T> inline void FunctorB<T>::Call(F32 x, F32 y) { (owner->*fn)(x, y); }
template <class T> inline void EventFunctor<T>::Call(int thread)
{
    if (owner && fn) (owner->*fn)(thread);
}
template <class T, class V> inline void LazyValue<T, V>::Set(const void* v)
{
    valid = 1;
    value = *(const V*)v;
}
template <class T, class V> inline void LazyValue<T, V>::Get(void* out)
{
    if (!valid) (owner->*fn)();
    *(V*)out = value;
}

#endif
