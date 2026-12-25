#ifndef GAME_INLINE_CAST_SEGMENT_H
#define GAME_INLINE_CAST_SEGMENT_H
// A ray cast with a short parameter list.
#include "game/collision.h"
#include "game/query.h"
#include "game/unit.h"

// a | b, cleared first: the operator of Flags gives other code here.
static inline Flags Combine(const Flags& a, const Flags& b)
{
    Flags r;
    r.Clear();
    r.v = a.v | b.v;
    return r;
}

// Casts a segment and gives out the point, the normal and the surface type of the nearest hit; 0 if nothing was hit.
// solid: test the entities in kLayerWorld, actors: test those in kLayerActors (every CActor). The particles use it
// for their collisions.
extern "C" UNIT_INLINE int Collision__CastSegment(const Vec3f* to, const Vec3f* from, Vec3f* point, Vec3f* normal, int* surface, int solid,
                           int actors)
{
    CQueryLine query;
    query.GetRay().SetMode(kRayNearest);
    query.GetRay().SetSegment(*from, *to);
    query.includeMask = Combine(solid ? kLayerWorld : kLayerNone, actors ? kLayerActors : kLayerNone);
    gCollision->pool.Rewind();
    RayHit hit;
    if (Cast(query, hit)) {
        *point = hit.pos;
        *normal = hit.normal;
        *surface = hit.surface;
        return 1;
    }
    return 0;
}

#endif
