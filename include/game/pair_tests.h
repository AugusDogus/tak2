#ifndef GAME_PAIR_TESTS_H
#define GAME_PAIR_TESTS_H
// Inline parts of the tests of two shapes. They read the bits kRayHitFront, kObbObbSpheres and so on from memory, as the original does. So
// the unit collision, which defines these constants, includes this header before it: behind the definitions the compiler uses the values.
#include "game/collision.h"
#include "game/functions.h"

// ---- Pairs ----

// The full test of each pair class. It runs once, the result stays in the pair.
static inline int Test(RayMeshPair* pair) { return pair->Test(); }
static inline int Test(RayObbPair* pair)
{
    if (!(pair->done & kRayObbTested)) RayObbPair__Test(pair);
    return pair->hit;
}
static inline int Test(ObbMeshPair* pair)
{
    if (!(pair->done & kObbMeshTested)) pair->Test();
    return pair->hit;
}
static inline int Test(ObbObbPair* pair) { return pair->Test(); }
static inline int Test(RayAabbPair* pair)
{
    if (!(pair->done & kRayAabbTested)) RayAabbPair__Test(pair);
    return pair->hit;
}
static inline int Test(AabbMeshPair* pair)
{
    if (!(pair->done & kAabbMeshTested)) AabbMeshPair__Test(pair);
    return pair->hit;
}
static inline int Test(AabbObbPair* pair) { return pair->Test(); }
static inline int Test(AabbAabbPair* pair)
{
    if (pair->done & kAabbAabbTested) return pair->hit;
    pair->hit = 0;
    pair->done |= kAabbAabbTested;
    return pair->hit = pair->a->box.Overlaps(pair->b->box);
}
static inline int Test(RaySpherePair* pair)
{
    if (!(pair->done & kRaySphereTested)) RaySpherePair__Test(pair);
    return pair->hit;
}
static inline int Test(SphereMeshPair* pair)
{
    if (!(pair->done & kSphereMeshTested)) SphereMeshPair__Test(pair);
    return pair->hit;
}
static inline int Test(SphereObbPair* pair) { return pair->Test(); }

// The cheap test of the bounding spheres that comes before Test.
static inline int TestSpheres(ObbObbPair* pair)
{
    if (!(pair->done & kObbObbSpheres)) {
        Vec3f d = pair->a->Pos() - pair->b->Pos();
        float r = pair->a->radius + pair->b->radius;
        pair->spheresHit = LenSq(d.Ref()) < r * r;
        pair->done |= kObbObbSpheres;
    }
    return pair->spheresHit;
}
static inline int TestSpheres(SphereObbPair* pair)
{
    if (!(pair->done & kSphereObbSpheres)) {
        Vec3f d = pair->sphere->Center() - pair->box->Pos();
        float r = pair->sphere->radius + pair->box->radius;
        pair->spheresHit = LenSq(d.Ref()) < r * r;
        pair->done |= kSphereObbSpheres;
    }
    return pair->spheresHit;
}

// ---- Rays ----

static inline U32 Mode(const RayShape* ray) { return ray->flags & kRayModeMask; }
static inline bool CountsFront(const RayShape* ray, const F32& t) { return RayShape::Has(ray->flags, kRayHitFront) && ray->InRange(t); }
static inline bool CountsBack(const RayShape* ray, const F32& t) { return RayShape::Has(ray->flags, kRayHitBack) && ray->InRange(t); }
// Rays that hit both sides also hit a shape in which they start or end.
static inline bool HitsBothSides(const RayShape* ray) { return (ray->flags & kRaySideMask) == kRayHitBoth; }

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

// ---- Two oriented boxes ----

static inline U32 HasRelative(const ObbObbPair* pair) { return pair->done & kObbObbRelative; }
// Sets the frame of a relative to b without the distance of the centres.
static inline void SetRelative(ObbObbPair* pair, Mat33 rows) { pair->relative.Set(rows); }
static inline void MarkRelative(ObbObbPair* pair) { pair->done |= kObbObbRelative; }
static inline void MarkPoints(ObbObbPair* pair) { pair->done |= kObbObbPoints; }

// ---- The cut of a plane and an oriented box ----

// Bits of the corners in PlaneCut::valid: 1 << number of the corner.
extern "C" {
extern const U8 kCorner0, kCorner1, kCorner2, kCorner3, kCorner4, kCorner5;
}

// IsZero of math/vec.h with the arguments swapped: v / n cannot be calculated.
static inline bool TooSmall(float v, float n)
{
    unsigned e = (*(unsigned*)&n >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&v >> 23) & 0xff) >= e + 127;
    return true;
}
inline void PlaneCut::Mark(U8 b)
{
    valid |= b;
    fresh |= b;
}
// Corner i on an edge of the box: two coordinates come from the box, the third is the given number divided by that of the normal.
inline void PlaneCut::SolveX(int i, U8 b, float x, float y, float z, const Vec3f& n)
{
    Self(v[i]).Set(x, y, z);
    if (!TooSmall(X(v[i]), n.x)) SetX(v[i], X(v[i]) / n.x);
    else SetX(v[i], 0.0f);
    Mark(b);
}
inline void PlaneCut::SolveY(int i, U8 b, float y, float x, float z, const Vec3f& n)
{
    Self(v[i]).Set(x, y, z);
    if (!TooSmall(Y(v[i]), n.y)) SetY(v[i], Y(v[i]) / n.y);
    else SetY(v[i], 0.0f);
    Mark(b);
}
inline void PlaneCut::SolveZ(int i, U8 b, float z, float x, float y, const Vec3f& n)
{
    Self(v[i]).Set(x, y, z);
    if (!TooSmall(Z(v[i]), n.z)) SetZ(v[i], Z(v[i]) / n.z);
    else SetZ(v[i], 0.0f);
    Mark(b);
}
// The plane goes through p with the normal n, in the frame of the box; 0 if it misses the box.
inline int PlaneCut::Cut(const ObbShape* box, const Vec3f& n, const Vec3f& p)
{
    valid = 0;
    fresh = 0;
    Vec3f h = box->Half();
    if (n.x < 0.0f) h.x = -h.x;
    if (n.y < 0.0f) h.y = -h.y;
    if (n.z < 0.0f) h.z = -h.z;
    Vec3f e = h.Ref() * n;
    float r = e.x + e.y + e.z;
    float d = Dot(n, p);
    if (d > r || d < -r) return 0;
    r = e.y + e.z - e.x;
    if (d > r) {
        SolveX(5, kCorner5, d - e.y - e.z, h.y, h.z, n);
        v[0] = v[5];
        valid |= kCorner0;
    }
    if (d < -r) {
        SolveX(2, kCorner2, d + e.y + e.z, -h.y, -h.z, n);
        v[3] = v[2];
        valid |= kCorner3;
    }
    if (!(valid & (kCorner1 | kCorner2)) || !(valid & (kCorner4 | kCorner5))) {
        r = e.x - e.y + e.z;
        if (d > r) {
            SolveY(1, kCorner1, d - e.x - e.z, h.x, h.z, n);
            v[2] = v[1];
            valid |= kCorner2;
        }
        if (d < -r) {
            SolveY(4, kCorner4, d + e.x + e.z, -h.x, -h.z, n);
            v[5] = v[4];
            valid |= kCorner5;
        }
    }
    if (!(valid & (kCorner3 | kCorner4)) || !(valid & (kCorner0 | kCorner1))) {
        r = e.x + e.y - e.z;
        if (d > r) {
            SolveZ(3, kCorner3, d - e.x - e.y, h.x, h.y, n);
            v[4] = v[3];
            valid |= kCorner4;
        }
        if (d < -r) {
            SolveZ(0, kCorner0, d + e.x + e.y, -h.x, -h.y, n);
            v[1] = v[0];
            valid |= kCorner1;
        }
    }
    if (!(valid & kCorner0)) {
        SolveY(0, kCorner0, d + e.x - e.z, -h.x, h.z, n);
    }
    if (!(valid & kCorner1)) {
        SolveX(1, kCorner1, d + e.y - e.z, -h.y, h.z, n);
    }
    if (!(valid & kCorner2)) {
        SolveZ(2, kCorner2, d - e.x + e.y, h.x, -h.y, n);
    }
    if (!(valid & kCorner3)) {
        SolveY(3, kCorner3, d - e.x + e.z, h.x, -h.z, n);
    }
    if (!(valid & kCorner4)) {
        SolveX(4, kCorner4, d - e.y + e.z, h.y, -h.z, n);
    }
    if (!(valid & kCorner5)) {
        SolveZ(5, kCorner5, d + e.x - e.y, -h.x, h.y, n);
    }
    return 1;
}

#endif
