#ifndef GAME_INLINE_QUERY_LINE_H
#define GAME_INLINE_QUERY_LINE_H
#include "game/query.h"

// Not in query.h: collision/ray_queries.cpp has a copy of each inline member of CQueryLine, but not of this one.
inline CQueryLine::CQueryLine(const TypeId& id, int) : CQuery(id, 0)
{
    selectShape = 0;
    SetShape(&ray);
}

// The same query with a ray that collects its flags before it stores them. Only Water__BakeShadows needs it.
inline RayShape::RayShape(int)
{
    type = kShapeRay;
    ZeroVec(start);
    dir.Set(1.0f, 0.0f, 0.0f);
    Bits f;
    f.v = 0;
    f.Set2(kRayHitBoth, kRaySideMask);
    f.Set2(kRaySegment, kRayRangeMask);
    f.Set2(kRayAll, kRayModeMask);
    flags = f.v;
    active = 0;
    t0 = 0.0f;
    t1 = 1.0f;
}
inline CQueryLine::CQueryLine(const TypeId& id, int, int) : CQuery(id), ray(0)
{
    selectShape = 0;
    SetShape(&ray);
}

#endif
