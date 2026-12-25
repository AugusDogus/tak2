#ifndef GAME_INLINE_ALIGNED_NEW_H
#define GAME_INLINE_ALIGNED_NEW_H
#include "game/functions.h"

// new (8) T: aligned memory. With throw(), so that the compiler tests for null before it calls the constructor.
static inline void* operator new(unsigned size, int alignment) throw() { return MemAlloc(size, alignment); }

#endif
