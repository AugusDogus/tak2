#ifndef GAME_INLINE_SIMPLE_H
#define GAME_INLINE_SIMPLE_H
// Small helpers of CSimple.
#include "game/collision.h"
#include "game/simple.h"

static inline void SetBox(ObbShape& shape, const Aabb& b)
{
    shape.box.Set(b.lo, b.hi);
    shape.radius = shape.box.hi.Length();
    { Vec3f u, v, w; }              // only its stack space remains
}
#endif
