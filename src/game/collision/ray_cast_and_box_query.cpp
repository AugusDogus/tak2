// A ray cast with a short parameter list, and the members of CQueryAabb.
#include "game/functions.h"
#include "game/collision.h"
#include "game/query.h"
#include "game/query_aabb.h"
#include "game/unit.h"
#include "game/inline/helpers.h"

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

#ifndef WHOLE_UNIT       // there the compiler makes it
CQueryAabb::~CQueryAabb() {}
#endif

// The volume in which entities are looked for is the box itself.
UNIT_INLINE int CQueryAabb::GetStageVolume(StageVolume* out)
{
    out->kind = StageVolume::kBox;
    out->box.lo = box.Lo();
    out->box.hi = box.Hi();
    return 1;
}

#ifndef WHOLE_UNIT      // there it is the inline one of game/inline/query_aabb.h
const char* CQueryAabb::GetTypeName() { return "Aabb"; }
#endif
