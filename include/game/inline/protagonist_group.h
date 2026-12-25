#ifndef GAME_INLINE_PROTAGONIST_GROUP_H
#define GAME_INLINE_PROTAGONIST_GROUP_H
// Members of ProtagonistNode with constants. Not in game/rigid_body.h: the numbers of the constants would change the code of other
// files (docs/source_layout.md, Order and constants).
#include "game/rigid_body.h"

inline float ProtagonistNode::CenterX(const RectXZ& r) { return (r.minX + r.maxX) * 0.5f; }
inline float ProtagonistNode::CenterZ(const RectXZ& r) { return (r.minZ + r.maxZ) * 0.5f; }
inline int ProtagonistNode::CompareCenters(const RectXZ& a, const RectXZ& b, int axis)
{
    float d;
    if (axis == 0) d = CenterX(a) - CenterX(b);
    else d = CenterZ(a) - CenterZ(b);
    if (d > 0.0001f) return 1;
    if (d < -0.0001f) return -1;
    return 0;
}

#endif
