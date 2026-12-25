#ifndef GAME_INLINE_FUNCTOR_H
#define GAME_INLINE_FUNCTOR_H
// A file that includes this has the vtables of the functors that it makes. Without it, declare them `extern template`.
#include "game/functor.h"

template <class T> inline void FunctorA<T>::Call() { (owner->*fn)(); }
template <class T> inline void FunctorB<T>::Call() { (owner->*fn)(); }

#endif
