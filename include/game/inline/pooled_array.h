#ifndef GAME_INLINE_POOLED_ARRAY_H
#define GAME_INLINE_POOLED_ARRAY_H
#include "game/pool.h"

// In a pool the elements belong to the array, on the heap they are a block of their own.
template <class E> inline PooledArray<E>::~PooledArray()
{
    if (!pool && data) operator delete[](data);
}

#endif
