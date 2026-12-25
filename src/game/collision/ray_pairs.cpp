// Rays against an axis-aligned box, an oriented box, a sphere and the terrain meshes: the tests of the four ray pairs.
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/collision.h"
#include "game/inline/collision_pairs.h"
#include "game/pair_tests.h"
#include "game/pool.h"
#include "game/terrain_walk.h"

// ---- Constants ----

extern "C" {
extern const U32 kRayNoLimit, kRayHitNone;     // no code uses them
const U32 kRayNoLimit = 0x00;
const U32 kRayFromT0 = 0x01;
const U32 kRayToT1 = 0x02;
const U32 kRaySegment = 0x03;
const U32 kRayHitNone = 0x00;
const U32 kRayHitFront = 0x04;
const U32 kRayHitBack = 0x08;
const U32 kRayHitBoth = 0x0C;
const U32 kRayAll = 0x00;
const U32 kRayNearest = 0x10;
const U32 kRayFarthest = 0x20;
const U32 kRayAny = 0x30;
const U32 kRayRangeMask = 0x03;
const U32 kRaySideMask = 0x0C;
const U32 kRayModeMask = 0x30;

// `done` of the pairs, see the enums in game/collision.h. No code uses those that game/collision.h does not have.
extern const U32 kRayAabbEntryPos, kRayAabbExitPos;
const U32 kRayAabbTested = CollisionPair::kDoneTest;
const U32 kRayAabbEntryPos = 0x02;
const U32 kRayAabbExitPos = 0x04;

const U32 kRayObbTested = CollisionPair::kDoneTest;
const U32 kRayObbEntryPos = RayObbPair::kDoneEntryPos;
const U32 kRayObbEntryNormal = RayObbPair::kDoneEntryNormal;
const U32 kRayObbExitPos = RayObbPair::kDoneExitPos;
const U32 kRayObbExitNormal = RayObbPair::kDoneExitNormal;

extern const U32 kRaySphereFarPos, kRaySphereFarNormal, kRaySphereNearPos, kRaySphereNearNormal;
const U32 kRaySphereTested = CollisionPair::kDoneTest;
const U32 kRaySphereFarPos = 0x02;
const U32 kRaySphereFarNormal = 0x04;
const U32 kRaySphereNearPos = 0x08;
const U32 kRaySphereNearNormal = 0x10;
}

// ---- Rays ----

// Makes the pair the kept hit of its ray.
template <class Pair> static inline void Keep(Pair* pair)
{
    pair->linked = 1;
    CollisionPair* prev = pair->ray->hit;
    pair->ray->hit = pair;
    pair->prevHit = prev;
}

// ---- Boxes ----

static inline int Clip(RayAabbPair* pair)
{
    pair->entry.t = -kFarT;
    pair->exit.t = kFarT;
    return ClipLine(pair->box->box, pair->ray->start, pair->ray->dir, pair->entry.face, pair->entry.t, pair->exit.face, pair->exit.t);
}
static inline int Clip(RayObbPair* pair)
{
    Vec3f start = ObbShape::Rows(pair->ray->start - *pair->box->pos, *pair->box->rot);
    Vec3f dir = ObbShape::Rows(pair->ray->dir, *pair->box->rot);
    pair->entry.t = -kFarT;
    pair->exit.t = kFarT;
    return ClipLine(pair->box->box, start, dir, pair->entry.face, pair->entry.t, pair->exit.face, pair->exit.t);
}

static inline void GetFaceNormal(const AabbShape*, U32 face, Vec3f& out)
{
    Vec3f n;
    switch (face) {
    case 0: n.Set(-1.0f, 0.0f, 0.0f); break;
    case 1: n.Set(1.0f, 0.0f, 0.0f); break;
    case 2: n.Set(0.0f, -1.0f, 0.0f); break;
    case 4: n.Set(0.0f, 0.0f, -1.0f); break;
    case 5: n.Set(0.0f, 0.0f, 1.0f); break;
    case 3:
    default: n.Set(0.0f, 1.0f, 0.0f); break;
    }
    out = n;
}
static inline Vec3f Axis(const Mtx33& rot, int i)
{
    switch (i) {
    case 0:
    default: return Vec3f(rot.m[0], rot.m[1], rot.m[2]);
    case 1: return Vec3f(rot.m[3], rot.m[4], rot.m[5]);
    case 2: return Vec3f(rot.m[6], rot.m[7], rot.m[8]);
    }
}
static inline void GetFaceNormal(const ObbShape* box, int face, Vec3f& out)
{
    if ((face & 1) == 0) out = -Axis(*box->rot, (U32)face >> 1);
    else out = Axis(*box->rot, (U32)face >> 1);
}

// ---- Spheres ----

static inline void Clear(RaySpherePair* pair)
{
    pair->hit = 0;
    pair->farCounts = 0;
    pair->nearCounts = 0;
}
template <class Pair> static inline void Clear(Pair* pair)
{
    pair->hit = 0;
    pair->entered = 0;
    pair->left = 0;
}
static inline void SetPos(RaySpherePair* pair, float t) { pair->ray->At(t, pair->pos); }
static inline void SetPos(RayObbPair* pair, float t) { pair->ray->At(t, pair->pos); }
static inline void SetNormal(RaySpherePair* pair)
{
    pair->normal = ((pair->pos - pair->sphere->center) * (1.0f / pair->sphere->radius)).Ref();
}

// ---- Terrain ----

static inline PooledArray<TriangleHit>* NewHits(MarkPool* pool)
{
    if (pool) return new (pool) PooledArray<TriangleHit>(pool);
    return new PooledArray<TriangleHit>(5);
}
// Gives n bytes at the end of an array in a pool back.
static inline bool Shrink(PooledArray<TriangleHit>* hits, int n)
{
    MarkPool* pool = hits->pool;
    int end = hits->end;
    if (pool->base + (end - n - sizeof(PooledObject)) < (char*)hits) return false;
    if (end == pool->top) {
        pool->top = end - n;
        hits->self = pool->top;
        hits->end = pool->top;
    } else {
        hits->end = end - n;
    }
    return true;
}
static inline void RemoveLast(PooledArray<TriangleHit>* hits, int n)
{
    if (hits->pool) {
        if (!Shrink(hits, n * sizeof(TriangleHit))) return;
        hits->cap -= n;
    }
    hits->count -= n;
}

static inline bool HitPlaneOf(const RayShape* ray, GP(TerrainTriangle)& triangle, F32* t, Vec3f* pos)
{
    const Vec3f& n = triangle->Normal();
    if (!HitPlane(ray, n, triangle->P0(), t)) return false;
    *pos = ray->start + ray->dir * *t;
    return true;
}
static inline bool HitTriangle(RayMeshPair* pair, TriangleHit* hit)
{
    bool r = false;
    if (HitPlaneOf(pair->ray, hit->triangle, &hit->t, &hit->pos) && TerrainTriangle__ContainsPoint(hit->triangle, &hit->pos)) r = true;
    return r;
}
// The same for pair->current, written out because a pointer to it gives other code.
static inline bool HitCurrent(RayMeshPair* pair)
{
    bool r = false;
    if (HitPlaneOf(pair->ray, pair->current.triangle, &pair->current.t, &pair->current.pos) &&
        TerrainTriangle__ContainsPoint(pair->current.triangle, &pair->current.pos)) r = true;
    return r;
}
// Finds the next triangle that the ray hits and puts it into current.
static inline bool FindHit(RayMeshPair* pair)
{
    while ((pair->current.triangle = pair->walk.Next()) != 0) {
        if (HitCurrent(pair)) {
            LineToTerrain__SetHitPoint(&pair->walk.parts.walk, &pair->current.pos);
            return true;
        }
    }
    return false;
}
static inline bool Start(RayMeshPair* pair, const Vec3f& from, const Vec3f& to)
{
    pair->walk.SetSegment(from, to);
    return pair->walk.First(pair->mesh);
}
static inline bool StartNearest(RayMeshPair* pair)
{
    if (Start(pair, pair->ray->At(pair->ray->t0), pair->ray->At(pair->ray->t1))) {
        pair->prevLimit = pair->ray->t1;
        return true;
    }
    return false;
}
static inline bool StartFarthest(RayMeshPair* pair)
{
    if (Start(pair, pair->ray->At(pair->ray->t1), pair->ray->At(pair->ray->t0))) {
        pair->prevLimit = pair->ray->t0;
        return true;
    }
    return false;
}
static inline bool StartAny(RayMeshPair* pair)
{
    if (!pair->ray->hit && Start(pair, pair->ray->At(pair->ray->t0), pair->ray->At(pair->ray->t1))) return true;
    return false;
}

extern "C" {
// Ray against an axis-aligned box. The original takes the box as centred on the world origin: it reads box.hi as half size and never box.lo.
void RayAabbPair__Test(RayAabbPair* pair)
{
    pair->done |= CollisionPair::kDoneTest;
    if (Clip(pair) && pair->ray->Overlaps(pair->entry.t, pair->exit.t)) {
        pair->hit = 1;
        pair->entered = CountsFront(pair->ray, pair->entry.t);
        pair->left = CountsBack(pair->ray, pair->exit.t);
        switch (Mode(pair->ray)) {
        case RayShape::kAll:
            return;
        case RayShape::kNearest:
            pair->prevLimit = pair->ray->t1;
            if (pair->entered) {
                if (!pair->ray->Nearer(pair->entry.t)) return;
                pair->ray->At(pair->entry.t, pair->pos);
                GetFaceNormal(pair->box, pair->entry.face, pair->normal);
            } else if (pair->left && pair->ray->Nearer(pair->exit.t)) {
                pair->ray->At(pair->exit.t, pair->pos);
                GetFaceNormal(pair->box, pair->exit.face, pair->normal);
            } else {
                if (!HitsBothSides(pair->ray) || !pair->ray->Nearer(pair->ray->t0)) return;
                pair->ray->At(pair->ray->t0, pair->pos);
                pair->normal = -Unit(pair->ray->dir);
            }
            Keep(pair);
            return;
        case RayShape::kFarthest:
            pair->prevLimit = pair->ray->t0;
            if (pair->left) {
                if (!pair->ray->Farther(pair->exit.t)) return;
                pair->ray->At(pair->exit.t, pair->pos);
                GetFaceNormal(pair->box, pair->exit.face, pair->normal);
            } else if (pair->entered && pair->ray->Farther(pair->entry.t)) {
                pair->ray->At(pair->entry.t, pair->pos);
                GetFaceNormal(pair->box, pair->entry.face, pair->normal);
            } else {
                if (!HitsBothSides(pair->ray) || !pair->ray->Farther(pair->ray->t1)) return;
                pair->ray->At(pair->ray->t1, pair->pos);
                pair->normal = Unit(pair->ray->dir);
            }
            Keep(pair);
            return;
        case RayShape::kAny:
            if (!pair->ray->hit) Keep(pair);
            return;
        default:
            Clear(pair);
            return;
        }
    } else
        Clear(pair);
}

// Ray against an oriented box.
void RayObbPair__Test(RayObbPair* pair)
{
    pair->done |= CollisionPair::kDoneTest;
    if (!Clip(pair) || !pair->ray->Overlaps(pair->entry.t, pair->exit.t)) {
        Clear(pair);
        return;
    }
    pair->hit = 1;
    pair->entered = CountsFront(pair->ray, pair->entry.t);
    pair->left = CountsBack(pair->ray, pair->exit.t);
    switch (Mode(pair->ray)) {
    case RayShape::kNearest:
        pair->prevLimit = pair->ray->t1;
        if (pair->entered) {
            if (!pair->ray->Nearer(pair->entry.t)) return;
            SetPos(pair, pair->entry.t);
            GetFaceNormal(pair->box, pair->entry.face, pair->normal);
        } else if (pair->left && pair->ray->Nearer(pair->exit.t)) {
            SetPos(pair, pair->exit.t);
            GetFaceNormal(pair->box, pair->exit.face, pair->normal);
        } else if (HitsBothSides(pair->ray) && pair->ray->Nearer(pair->ray->t0)) {
            SetPos(pair, pair->ray->t0);
            pair->normal = -Unit(pair->ray->dir);
        } else
            return;
        Keep(pair);
        break;
    case RayShape::kFarthest:
        pair->prevLimit = pair->ray->t0;
        if (pair->left) {
            if (!pair->ray->Farther(pair->exit.t)) return;
            SetPos(pair, pair->exit.t);
            GetFaceNormal(pair->box, pair->exit.face, pair->normal);
        } else if (pair->entered && pair->ray->Farther(pair->entry.t)) {
            SetPos(pair, pair->entry.t);
            GetFaceNormal(pair->box, pair->entry.face, pair->normal);
        } else if (HitsBothSides(pair->ray) && pair->ray->Farther(pair->ray->t1)) {
            SetPos(pair, pair->ray->t1);
            pair->normal = Unit(pair->ray->dir);
        } else
            return;
        Keep(pair);
        break;
    case RayShape::kAny:
        if (!pair->ray->hit) Keep(pair);
        return;
    case RayShape::kAll:
        return;
    default:
        Clear(pair);
        return;
    }
}

// Ray against a sphere. The discriminant has r * r where a * r * r is right, so the result only holds for a direction of length 1.
// farT is the larger root, where the ray leaves, but it is the one that kRayHitFront and the nearest mode look at first.
void RaySpherePair__Test(RaySpherePair* pair)
{
    pair->done |= CollisionPair::kDoneTest;
    Vec3f d = pair->ray->start - pair->sphere->center;
    float a = Dot(pair->ray->dir, pair->ray->dir);
    float b = Dot(d.Ref(), pair->ray->dir);
    float r = pair->sphere->radius;
    float c = Dot(d.Ref(), d.Ref());
    float disc = b * b + r * r - a * c;
    if (disc < 0.0f) goto miss;
    disc = sqrtf(disc);
    pair->farT = disc - b;
    pair->nearT = -disc - b;
    if (IsZero(a, pair->farT)) goto miss;
    pair->farT = pair->farT / a;
    if (IsZero(a, pair->nearT)) goto miss;
    pair->nearT = pair->nearT / a;
    if (!pair->ray->Overlaps(pair->farT, pair->nearT)) goto miss;
    pair->hit = 1;
    pair->farCounts = CountsFront(pair->ray, pair->farT);
    pair->nearCounts = CountsBack(pair->ray, pair->nearT);
    switch (Mode(pair->ray)) {
    case RayShape::kAll:
        return;
    case RayShape::kNearest:
        pair->prevLimit = pair->ray->t1;
        if (pair->farCounts) {
            if (!pair->ray->Nearer(pair->farT)) return;
            SetPos(pair, pair->farT);
        } else if (pair->nearCounts && pair->ray->Nearer(pair->nearT)) SetPos(pair, pair->nearT);
        else {
            if (!HitsBothSides(pair->ray) || !pair->ray->Nearer(pair->ray->t0)) return;
            SetPos(pair, pair->ray->t0);
        }
        SetNormal(pair);
        Keep(pair);
        break;
    case RayShape::kFarthest:
        pair->prevLimit = pair->ray->t0;
        if (pair->nearCounts) {
            if (!pair->ray->Farther(pair->nearT)) return;
            SetPos(pair, pair->nearT);
        } else if (pair->farCounts && pair->ray->Farther(pair->farT)) SetPos(pair, pair->farT);
        else {
            if (!HitsBothSides(pair->ray) || !pair->ray->Farther(pair->ray->t1)) return;
            SetPos(pair, pair->ray->t1);
        }
        SetNormal(pair);
        Keep(pair);
        break;
    case RayShape::kAny:
        if (!pair->ray->hit) Keep(pair);
        break;
    default:
        goto miss;
    }
    return;
miss:
    Clear(pair);
}

// Ray against the terrain meshes. kRayAll collects the hits in an array, the other modes keep one in best. Returns whether there is a hit.
int RayMeshPair__Test(RayMeshPair* pair)
{
    switch (Mode(pair->ray)) {
    case RayShape::kAll: {
        bool started = Start(pair, pair->ray->At(pair->ray->t0), pair->ray->At(pair->ray->t1));
        if (!started || !(pair->hits = NewHits(pair->pool))) {
            Release(pair->walk);
            return 0;
        }
        pair->hits->count = 0;
        TriangleHit* hit = pair->hits->Alloc(1);
        if (!hit) {
            Release(pair->walk);
            return 0;
        }
        while ((hit->triangle = pair->walk.Next()) != 0) {
            if (HitTriangle(pair, hit)) {
                hit = pair->hits->Alloc(1);
                if (!hit) {
                    Release(pair->walk);
                    return pair->hits->Count() > 0;
                }
            }
        }
        RemoveLast(pair->hits, 1);
        return pair->hits->Count() > 0;
    }
    case RayShape::kNearest:
        if (!StartNearest(pair)) return 0;
        while (FindHit(pair)) {
            if (pair->ray->Nearer(pair->current.t)) pair->best = pair->current;
        }
        break;
    case RayShape::kFarthest:
        if (!StartFarthest(pair)) return 0;
        while (FindHit(pair)) {
            if (pair->ray->Farther(pair->current.t)) pair->best = pair->current;
        }
        break;
    case RayShape::kAny:
        if (!StartAny(pair)) return 0;
        while (FindHit(pair)) {
            pair->ray->t = pair->current.t;
            pair->best = pair->current;
            Release(pair->walk);
            break;
        }
        break;
    }
    if (!pair->best.triangle) return 0;
    CollisionPair* prev = pair->ray->hit;
    pair->ray->hit = pair;
    pair->prevHit = prev;
    return 1;
}
}

#include "math/plain_calls_end.h"
