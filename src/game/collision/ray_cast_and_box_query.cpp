// A ray cast with a short parameter list, and the members of CQueryAabb.
#include "game/functions.h"
#include "game/collision.h"
#include "game/query.h"

// a | b, cleared first: the operator of Flags gives other code here.
static inline Flags Combine(const Flags& a, const Flags& b)
{
    Flags r;
    r.Clear();
    r.v = a.v | b.v;
    return r;
}

static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

// Casts a segment and gives out the point, the normal and the surface type of the nearest hit; 0 if nothing was hit.
// solid: test the entities in kLayerC0000000, actors: test those in kLayer10000000 (every CActor). The particles use it
// for their collisions.
extern "C" int Collision__CastSegment(const Vec3f* to, const Vec3f* from, Vec3f* point, Vec3f* normal, int* surface, int solid,
                           int actors)
{
    CQueryLine query;
    query.GetRay().SetMode(kRayNearest);
    query.GetRay().SetSegment(*from, *to);
    query.includeMask = Combine(solid ? kLayerC0000000 : kLayerNone, actors ? kLayer10000000 : kLayerNone);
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

CQueryAabb::~CQueryAabb() {}

// CQueryAabb::StageEntity_v00: the volume in which entities are looked for is the box itself.
extern "C" int CQueryAabb__GetStageVolume(CQueryAabb* self, StageVolume* out)
{
    out->kind = StageVolume::kBox;
    out->box.lo = self->box.Lo();
    out->box.hi = self->box.Hi();
    return 1;
}

const char* CQueryAabb::GetTypeName() { return "Aabb"; }
