// The ray queries CQueryLine and CQueryXZ, and the collision volumes of a body with a ray cast against them.
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/query.h"

extern "C" {
extern char CollisionVolumeSet__vtable[];             // vtable of CollisionVolumeSet
extern char RayObbPair__vtable[];             // vtable of RayObbPair
}

// RayObbPair on the stack, with an inline destructor. The virtual destructor of the header would be a call.
struct LocalRayObbPair : StackPooledObject {
    S32 kind;
    GP(RayShape) ray;
    GP(ObbShape) box;
    U32 done;
    S32 hit;
    S32 entered, left;
    RayCrossing entry, exit;
    Vec3f entryPos, entryNormal;
    Vec3f exitPos, exitNormal;
    S32 linked;
    GP(CollisionPair) prevHit;
    F32 prevLimit;
    Vec3f pos, normal;

    // Takes this pair out of the ray, if it is the kept hit.
    static void Unlink(RayShape* ray, void* pair, CollisionPair* prev, float limit)
    {
        if (ray->active && pair == ray->hit) {
            ray->hit = prev;
            ray->SetLimit(limit);
        }
    }
    void Unlink() { if (linked) Unlink(ray, this, prevHit, prevLimit); }
    LocalRayObbPair() : StackPooledObject(0) { vtable = RayObbPair__vtable; kind = kPairRayObb; ray = 0; box = 0; linked = 0; done = 0; }
    ~LocalRayObbPair() { vtable = RayObbPair__vtable; Unlink(); }
    void Set(RayShape* r, ObbShape* b) { Unlink(); box = b; linked = 0; done = 0; ray = r; }
    int Test() { RayObbPair__Test((RayObbPair*)(void*)this); return hit; }
    int Test(RayShape* r, ObbShape* b) { Set(r, b); return Test(); }
};
SIZE_CHECK(LocalRayObbPair, sizeof(RayObbPair));

// Copies what is known about the pair. The copy is not the kept hit of the ray.
static inline void Copy(RayObbPair& to, const LocalRayObbPair& from)
{
    to.ray = from.ray;
    to.box = from.box;
    to.done = from.done;
    if (to.done & kRayObbTested) {
        to.hit = from.hit;
        to.entered = from.entered;
        to.left = from.left;
        to.entry.face = from.entry.face;
        to.entry.t = from.entry.t;
        to.exit.face = from.exit.face;
        to.exit.t = from.exit.t;
    }
    if (to.done & kRayObbEntryPos) to.entryPos = from.entryPos;
    if (to.done & kRayObbEntryNormal) to.entryNormal = from.entryNormal;
    if (to.done & kRayObbExitPos) to.exitPos = from.exitPos;
    if (to.done & kRayObbExitNormal) to.exitNormal = from.exitNormal;
    to.linked = 0;
}

// The segment from t0 to t1 as the bounds of a query.
static inline int GetSegment(const RayShape& ray, StageVolume* out)
{
    out->kind = StageVolume::kSegment;
    out->start = ray.At(ray.t0).Ref();
    out->kind = StageVolume::kSegment;
    out->delta = (ray.dir * (ray.t1 - ray.t0)).Ref();
    return 1;
}

static inline ObbShape* Box(CollisionVolume& volume) { return &volume.box; }

// Before a cast: a line without direction becomes a point, a line without limits reaches from -40 to 40.
void CQueryLine::Begin()
{
    RayShape& r = ray;
    if (Abs(LenSq(r.dir)) < 0.0000001f) {
        r.dir.Set(0.0f, 0.0f, 1.0f);
        r.t0 = 0.0f;
        r.t1 = 0.0f;
        r.SetRange(kRaySegment);
    }
    if (!r.HasT0()) r.SetT0(-40.0f);
    if (!r.HasT1()) r.SetT1(40.0f);
    r.Begin();
}

void CQueryLine::End() { ray.End(); }

// The bounds. (CQueryLine::GetStageVolume; written as a member it would put the vtable into this file.)
extern "C" int CQueryLine__GetBounds(CQueryLine* self, StageVolume* out) { return GetSegment(self->ray, out); }

const char* CQueryLine::GetTypeName() { return "Line"; }

extern "C" {
// Constructor of CollisionVolumeSet.
CollisionVolumeSet* CollisionVolumeSet__ctor(CollisionVolumeSet* self, ObbShape* bounds, int count)
{
    self->capacity = count;
    self->count = count;
    self->current = count;
    OFF(void*, self, 0) = CollisionVolumeSet__vtable;
    self->bounds = bounds;
    self->volumes = new CollisionVolume[count];
    return self;
}

// Destructor
void CollisionVolumeSet__Destroy(CollisionVolumeSet* self, int flags)
{
    OFF(void*, self, 0) = CollisionVolumeSet__vtable;
    if (self->volumes) delete[] self->volumes;
    if (flags & 1) delete self;
}

void CollisionVolumeSet__DebugDraw(CollisionVolumeSet* self, int color)
{
    OrientedBox__DebugDraw(self->bounds, 6);
    for (unsigned i = 0; i < (unsigned)self->count; i++) OrientedBox__DebugDraw(Box(self->volumes[i]), color);
}

// The shape that is tested first. (CollisionVolumeSet::GetCollisionShape; written as a member it would put the vtable into this file.)
ObbShape* CollisionVolumeSet__GetShape(CollisionVolumeSet* self) { return self->bounds; }
}

// Rejects the pair with the bounds: only the volumes count.
int CollisionVolumeSet::RejectsPair(CollisionPair* pair) { return 1; }

// The volumes are visited only if the bounds were touched.
void CollisionVolumeSet::ReportCollision(int report, Touch* touch)
{
    if (report == kReportRejected) {
        current = -1;
        return;
    }
    current = count;
}

// The next volume, 0 behind the last one.
CollisionInterface* CollisionVolumeSet::NextChild()
{
    if (++current < count) return &volumes[current];
    return 0;
}

// Index of the volume that the ray hits, -1 if there is none. With a ray that keeps the nearest hit it is the nearest one. The pair of
// the hit is copied to out.
extern "C" int CollisionVolumeSet__CastRay(CollisionVolumeSet* self, RayShape* ray, RayObbPair* out)
{
    LocalRayObbPair pair;
    int best = -1;
    ray->Begin();
    pair.Set(ray, self->bounds);
    if (pair.Test()) {
        for (unsigned i = 0; i < (unsigned)self->count; i++) {
            if (pair.Test(ray, Box(self->volumes[i]))) {
                Copy(*out, pair);
                best = i;
            }
        }
    }
    ray->End();
    return best;
}

void CQueryXZ::Begin() { ray.Begin(); }

void CQueryXZ::End()
{
    ray.End();
    ray.At(ray.t, end);
}

// The bounds: a rectangle without extent. (CQueryXZ::GetStageVolume, see CQueryLine__GetBounds)
extern "C" int CQueryXZ__GetBounds(CQueryXZ* self, StageVolume* out)
{
    out->kind = StageVolume::kRect;
    RectXZ& r = out->rect;
    float x = self->ray.start.x;
    float z = self->ray.start.z;
    r.minX = x;
    r.maxX = x;
    r.minZ = z;
    r.maxZ = z;
    return 1;
}

const char* CQueryXZ::GetTypeName() { return "XZ"; }
