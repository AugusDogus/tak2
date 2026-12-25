// The ray queries CQueryLine and CQueryXZ, and the collision volumes of a body with a ray cast against them.
#include "game/functions.h"
#include "game/collision.h"
#include "game/inline/collision_pairs.h"
#include "game/inline/zones.h"
#include "game/query.h"

// The ray of CQueryXZ goes from 20 above the origin to 20 below it.
F32 kQueryXZHeight = 20.0f;
F32 kQueryXZBottom = -20.0f;        // no code uses it
F32 kQueryXZLength = 40.0f;

// Copies what is known about the pair, but not pos and normal. The copy is not the kept hit of the ray.
static inline void Copy(RayObbPair& to, const RayObbPair& from)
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

static inline int Test(RayObbPair& pair)
{
    pair.Test();
    return pair.hit;
}
static inline int Test(RayObbPair& pair, RayShape* ray, ObbShape* box)
{
    pair.Set(ray, box);
    return Test(pair);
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

int CQueryLine::GetStageVolume(StageVolume* out) { return GetSegment(ray, out); }

const char* CQueryLine::GetTypeName() { return "Line"; }

CollisionVolumeSet::CollisionVolumeSet(ObbShape* bounds, int count)
{
    capacity = count;
    this->count = count;
    current = count;
    this->bounds = bounds;
    volumes = new CollisionVolume[count];
}

CollisionVolumeSet::~CollisionVolumeSet() { if (volumes) delete[] volumes; }

extern "C" void CollisionVolumeSet__DebugDraw(CollisionVolumeSet* self, int color)
{
    OrientedBox__DebugDraw(self->bounds, 6);
    for (unsigned i = 0; i < (unsigned)self->count; i++) OrientedBox__DebugDraw(Box(self->volumes[i]), color);
}

// The shape that is tested first.
void* CollisionVolumeSet::GetCollisionShape() { return bounds; }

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

// Index of the last volume that the ray hits, -1 if there is none. It need not be the nearest one: RayObbPair::Set gives the ray its old
// limit back before each test. The pair of the hit is copied to out, without pos and normal (see Copy).
extern "C" int CollisionVolumeSet__CastRay(CollisionVolumeSet* self, RayShape* ray, RayObbPair* out)
{
    RayObbPair pair;
    int best = -1;
    ray->Begin();
    pair.Set(ray, self->bounds);
    if (Test(pair)) {
        for (unsigned i = 0; i < (unsigned)self->count; i++) {
            if (Test(pair, ray, Box(self->volumes[i]))) {
                Copy(*out, pair);
                best = i;
            }
        }
    }
    ray->End();
    return best;
}

// Not in retail: its linker dropped what nothing calls, but kept the constants. The code is a guess.
void CollisionVolumeSet__Dropped(F32* out) { out[0] = 2.0f; out[1] = 1.0f; }

void CQueryXZ::Begin() { ray.Begin(); }

void CQueryXZ::End()
{
    ray.End();
    ray.At(ray.t, end);
}

// A rectangle without extent.
int CQueryXZ::GetStageVolume(StageVolume* out)
{
    out->kind = StageVolume::kRect;
    RectXZ& r = out->rect;
    float x = ray.start.x;
    float z = ray.start.z;
    r.minX = x;
    r.maxX = x;
    r.minZ = z;
    r.maxZ = z;
    return 1;
}

const char* CQueryXZ::GetTypeName() { return "XZ"; }
