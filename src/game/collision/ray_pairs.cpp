// Rays against an axis-aligned box, an oriented box, a sphere and the terrain meshes: the tests of the four ray pairs.
#define OWNS_8021EC98
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"

// The largest range of t that a box is clipped with.
#define kFarT 3.39e38f

// ---- Rays ----

// Whether the ray has points between the parameters a and b, which may come in any order.
static inline bool Overlaps(const RayShape* ray, float a, float b)
{
    if (a > b) {
        float t = a;
        a = b;
        b = t;
    }
    switch (ray->flags & kRayRangeMask) {
    case 0: return false;
    case 1: return b >= ray->t0;
    case 2: return a <= ray->t1;
    default: return b >= ray->t0 && a <= ray->t1 && ray->t0 <= ray->t1;
    }
}
static inline bool Counts(const RayShape* ray, U32 side, const F32& t) { return RayShape::Has(ray->flags, side) && ray->InRange(t); }
// Rays that hit both sides also hit a shape in which they start or end.
static inline bool HitsBothSides(const RayShape* ray) { return (ray->flags & kRaySideMask) == kRayHitBoth; }

// Makes the pair the kept hit of its ray.
template <class Pair> static inline void Keep(Pair* pair)
{
    pair->linked = 1;
    CollisionPair* prev = pair->ray->hit;
    pair->ray->hit = pair;
    pair->prevHit = prev;
}

// ---- Boxes ----

static inline void SetCrossing(S32& face, F32& t, int f, float v)
{
    face = f;
    t = v;
}
// Clips the range t0 to t1 with the two faces of one axis. s: start of the ray, negated; d: its direction; h: half size of the box.
static inline int ClipAxis(float d, float s, float h, int axis, S32& face0, F32& t0, S32& face1, F32& t1)
{
    if (!IsZero(d, Abs(s) + h)) {
        float lo = (s - h) / d;
        float hi = (s + h) / d;
        if (!(lo > hi)) {
            if (lo > t1 || hi < t0) return 0;
            if (lo > t0) SetCrossing(face0, t0, axis * 2, lo);
            if (hi < t1) SetCrossing(face1, t1, axis * 2 + 1, hi);
        } else {
            if (hi > t1 || lo < t0) return 0;
            if (hi > t0) SetCrossing(face0, t0, axis * 2 + 1, hi);
            if (lo < t1) SetCrossing(face1, t1, axis * 2, lo);
        }
    } else {
        if (Abs(s) > h) return 0;
    }
    return 1;
}
// The points where the line enters and leaves the box from -half to half; 0 if it misses.
static inline int ClipBox(const Vec3f& start, const Vec3f& dir, const Aabb& box, S32& face0, F32& t0, S32& face1, F32& t1)
{
    if (ClipAxis(dir.x, -start.x, box.Hi().x, 0, face0, t0, face1, t1) &&
        ClipAxis(dir.y, -start.y, box.Hi().y, 1, face0, t0, face1, t1) &&
        ClipAxis(dir.z, -start.z, box.Hi().z, 2, face0, t0, face1, t1)) return 1;
    return 0;
}
static inline int Clip(RayAabbPair* pair)
{
    pair->entry.t = -kFarT;
    pair->exit.t = kFarT;
    return ClipBox(pair->ray->start, pair->ray->dir, pair->box->box, pair->entry.face, pair->entry.t, pair->exit.face, pair->exit.t);
}
static inline int Clip(RayObbPair* pair)
{
    Vec3f start = ObbShape::Rows(pair->ray->start - *pair->box->pos, *pair->box->rot);
    Vec3f dir = ObbShape::Rows(pair->ray->dir, *pair->box->rot);
    pair->entry.t = -kFarT;
    pair->exit.t = kFarT;
    return ClipBox(start, dir, pair->box->box, pair->entry.face, pair->entry.t, pair->exit.face, pair->exit.t);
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

static inline void SetSegment(LineToTerrain& walk, const Vec3f& from, const Vec3f& to)
{
    walk.from = from;
    walk.to = to;
}
static inline int Stamp(const TerrainMeshPart& part) { return part.stamp.current; }

// The triangles near a segment, one mesh part after the other. LineTerrainWalk seen from its pool.
struct LinePartWalk {
    GP(MarkPool) pool;
    GP(TerrainMesh) mesh;
    S32 part;
    LineToTerrain walk;

    int First(TerrainMesh* m)
    {
        mesh = m;
        for (part = 0; part < mesh->count; part++) {
            TerrainMeshPart* p = &mesh->parts[part];
            if (mesh->Active(*p) && LineToTerrain__Begin(&walk, p, (int)pool)) return 1;
        }
        return 0;
    }
    TerrainTriangle* Next()
    {
        TerrainTriangle* t = (TerrainTriangle*)LineToTerrain__Next(&walk, Stamp(mesh->parts[part]));
        if (t) return t;
        while (++part < mesh->count) {
            TerrainMeshPart* p = &mesh->parts[part];
            if (mesh->Active(*p) && LineToTerrain__Begin(&walk, p, (int)pool)) {
                t = (TerrainTriangle*)LineToTerrain__Next(&walk, p->stamp.current);
                if (t) return t;
            }
        }
        return 0;
    }
};
// The same for all meshes.
struct LineMeshWalk {
    GP(TerrainMesh) mesh;
    LinePartWalk parts;

    bool Valid() const { return mesh != 0; }
    bool First(MeshShape* shape)
    {
        mesh = shape->meshes.head;
        while (mesh) {
            if (parts.First(mesh)) break;
            mesh = mesh->next;
        }
        return Valid();
    }
    TerrainTriangle* Next()
    {
        TerrainTriangle* t = parts.Next();
        while (!t) {
            mesh = mesh->next;
            if (!mesh) break;
            if (parts.First(mesh)) t = parts.Next();
        }
        return t;
    }
    void SetSegment(const Vec3f& from, const Vec3f& to) { ::SetSegment(parts.walk, from, to); }
    // Ends the walk before its last triangle.
    void Stop() { CollideStack__ReleaseMarker(&parts.walk.found); }
    // Triangles behind this point need not be visited.
    void SetHitPoint(Vec3f* p) { LineToTerrain__SetHitPoint(&parts.walk, p); }
};
SIZE_CHECK(LineMeshWalk, sizeof(LineTerrainWalk));
// A macro, because an inline function gives other code in RayMeshPair__Test.
#define WALK(pair) ((LineMeshWalk*)&(pair)->walk)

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

// Dot and RayShape::HitPlane with one Ref more: the shared ones give other code in the loops of RayMeshPair__Test.
static inline float LoopDot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Ref().Sum(); }
static inline bool HitPlane(const RayShape* ray, const Vec3f& n, const Vec3f& p, F32* out)
{
    float den = LoopDot(n, ray->dir);
    U32 f = ray->flags;
    if ((!RayShape::Has(f, kRayHitFront) && den <= 0.0f) || (!RayShape::Has(f, kRayHitBack) && den >= 0.0f)) return false;
    float num = LoopDot(n, (p - ray->start).Ref());
    *out = num;
    if (IsZero(den, num)) return false;
    *out = *out / den;
    return ray->InRange(*out);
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
    while ((pair->current.triangle = WALK(pair)->Next()) != 0) {
        if (HitCurrent(pair)) {
            WALK(pair)->SetHitPoint(&pair->current.pos);
            return true;
        }
    }
    return false;
}
static inline bool Start(RayMeshPair* pair, const Vec3f& from, const Vec3f& to)
{
    WALK(pair)->SetSegment(from, to);
    return WALK(pair)->First(pair->mesh);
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
    pair->done |= 1;
    if (Clip(pair) && Overlaps(pair->ray, pair->entry.t, pair->exit.t)) {
        pair->hit = 1;
        pair->entered = Counts(pair->ray, kRayHitFront, pair->entry.t);
        pair->left = Counts(pair->ray, kRayHitBack, pair->exit.t);
        switch (pair->ray->flags & kRayModeMask) {
        case 0:
            return;
        case 0x10:      // kRayNearest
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
        case 0x20:      // kRayFarthest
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
        case 0x30:      // kRayAny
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
    pair->done |= 1;
    if (!Clip(pair) || !Overlaps(pair->ray, pair->entry.t, pair->exit.t)) {
        Clear(pair);
        return;
    }
    pair->hit = 1;
    pair->entered = Counts(pair->ray, kRayHitFront, pair->entry.t);
    pair->left = Counts(pair->ray, kRayHitBack, pair->exit.t);
    switch (pair->ray->flags & kRayModeMask) {
    case 0x10:      // kRayNearest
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
    case 0x20:      // kRayFarthest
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
    case 0x30:      // kRayAny
        if (!pair->ray->hit) Keep(pair);
        return;
    case 0:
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
    pair->done |= 1;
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
    if (!Overlaps(pair->ray, pair->farT, pair->nearT)) goto miss;
    pair->hit = 1;
    pair->farCounts = Counts(pair->ray, kRayHitFront, pair->farT);
    pair->nearCounts = Counts(pair->ray, kRayHitBack, pair->nearT);
    switch (pair->ray->flags & kRayModeMask) {
    case 0:
        return;
    case 0x10:      // kRayNearest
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
    case 0x20:      // kRayFarthest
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
    case 0x30:      // kRayAny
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
    switch (pair->ray->flags & kRayModeMask) {
    case 0: {       // kRayAll
        bool started = Start(pair, pair->ray->At(pair->ray->t0), pair->ray->At(pair->ray->t1));
        if (!started || !(pair->hits = NewHits(pair->pool))) {
            WALK(pair)->Stop();
            return 0;
        }
        pair->hits->count = 0;
        TriangleHit* hit = pair->hits->Alloc(1);
        if (!hit) {
            WALK(pair)->Stop();
            return 0;
        }
        while ((hit->triangle = WALK(pair)->Next()) != 0) {
            if (HitTriangle(pair, hit)) {
                hit = pair->hits->Alloc(1);
                if (!hit) {
                    WALK(pair)->Stop();
                    return pair->hits->Count() > 0;
                }
            }
        }
        RemoveLast(pair->hits, 1);
        return pair->hits->Count() > 0;
    }
    case 0x10:      // kRayNearest
        if (!StartNearest(pair)) return 0;
        while (FindHit(pair)) {
            if (pair->ray->Nearer(pair->current.t)) pair->best = pair->current;
        }
        break;
    case 0x20:      // kRayFarthest
        if (!StartFarthest(pair)) return 0;
        while (FindHit(pair)) {
            if (pair->ray->Farther(pair->current.t)) pair->best = pair->current;
        }
        break;
    case 0x30:      // kRayAny
        if (!StartAny(pair)) return 0;
        while (FindHit(pair)) {
            pair->ray->t = pair->current.t;
            pair->best = pair->current;
            WALK(pair)->Stop();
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
