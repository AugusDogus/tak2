// What a contact of two entities looks like: its points, the plane through them, how deep the shapes overlap, the surface types.
#define OWNS_802C1648
#include "game/functions.h"
#include "game/actor.h"
#include "game/collision.h"

enum { kMaxContactPoints = 20 };

extern "C" {
// Bits of ObbObbPair::done
extern S32 lbl_80407024, lbl_80407028, lbl_8040702C;
// Bits of ObbMeshPair::done
extern S32 lbl_80407040, lbl_80407044;

Vec3f Contact__CollectPoints(Contact* contact, int max, Vec3f* points, S32* count);
// The centre of touching triangle i; the first form returns 0 if there is no such triangle.
int TriangleCenter(MeshFaces* faces, int i, Vec3f* out) asm("MeshFaces__GetFaceCenter");
void GetTriangleCenter(Vec3f* out, MeshFaces* faces, int i) asm("MeshFaces__FaceCenter");      // returns *out by value
}
#define kObbRelative lbl_80407024       // 8
#define kObbPoints lbl_80407028         // 0x10
#define kObbAxis lbl_8040702C           // 0x20
#define kMeshCrossings lbl_80407040     // 8
#define kMeshInner lbl_80407044         // 0x10

// Room for the cursor of ObbMeshPair__FirstContactPoint and ObbMeshPair__NextContactPoint over the contact points of an ObbMeshPair.
struct ContactCursor {
    S32 face;
    Vec3f corners[6];
    U8 valid, fresh;
    S32 axis;
    S32 corner;
};
SIZE_CHECK(ContactCursor, 0x58);

// ---- Two oriented boxes ----

static inline Mtx44& Relative(ObbObbPair* pair) { return *(Mtx44*)pair->relative; }
static inline void SetRelative(ObbObbPair* pair, Mat33 rows) { Relative(pair).Set(rows); }
// Finds the contact points if that has not been done.
static inline void FindPoints(ObbObbPair* pair)
{
    if (!(pair->done & kObbPoints)) {
        pair->count = 0;
        if (!(pair->done & kObbRelative)) {
            SetRelative(pair, pair->a->rot->MulT(*pair->b->rot));
            pair->done |= kObbRelative;
        }
        Mtx44 inverse;
        ObbObbPair__ClipBoxEdges(pair, &Relative(pair), &pair->a->box.hi, pair->b, 8);
        Matrix__InvertOrthonormal(&Relative(pair), &inverse);
        ObbObbPair__ClipBoxEdges(pair, &inverse, &pair->b->box.hi, pair->a, 0);
        pair->done |= kObbPoints;
    }
}
static inline int CountPoints(ObbObbPair* pair)
{
    FindPoints(pair);
    return pair->count;
}
static inline Vec3f* GetPoint(ObbObbPair* pair, int i)
{
    if (!(pair->done & kObbPoints) || i < 0 || i >= pair->count) return 0;
    return &pair->points[i];
}
static inline const Vec3f& PushAxis(ObbObbPair* pair)
{
    if (!(pair->done & kObbAxis)) {
        FindPoints(pair);
        ObbObbPair__ComputePushAxis(pair);
    }
    return pair->pushAxis;
}

// ---- Oriented box and terrain ----

static inline PooledArray<Vec3f>* Crossings(ObbMeshPair* pair)
{
    if (!(pair->done & kMeshCrossings)) ObbMeshPair__CollectCrossings(pair);
    return pair->crossings;
}
static inline PooledArray<Vec3f>* Inner(ObbMeshPair* pair)
{
    if (!(pair->done & kMeshInner)) ObbMeshPair__CollectInnerVertices(pair);
    return pair->inner;
}
static inline const Vec3f& At(PooledArray<Vec3f>* points, int i) { return points->data[i]; }

// ---- Extent of a box along a direction ----

// The corner of the box that lies furthest along n, and the one furthest against it.
static inline Vec3f FrontCorner(const Aabb& box, const Vec3f& n)
{
    Vec3f c = box.hi;
    if (n.x < 0.0f) c.x = -c.x;
    if (n.y < 0.0f) c.y = -c.y;
    if (n.z < 0.0f) c.z = -c.z;
    return c;
}
static inline Vec3f BackCorner(const Aabb& box, const Vec3f& n)
{
    Vec3f c = box.hi;
    if (n.x > 0.0f) c.x = -c.x;
    if (n.y > 0.0f) c.y = -c.y;
    if (n.z > 0.0f) c.z = -c.z;
    return c;
}
static inline Vec3f FrontCorner(const ObbShape* box, const Vec3f& n)
{
    return (FrontCorner(box->box, ObbShape::Rows(n, *box->rot)) * *box->rot).Ref() + box->Pos();
}
static inline Vec3f BackCorner(const ObbShape* box, const Vec3f& n)
{
    return (BackCorner(box->box, ObbShape::Rows(n, *box->rot)) * *box->rot).Ref() + box->Pos();
}
// Distance of the lowest corner from the plane through p; both vectors in the frame of the box.
static inline float LowestCorner(const Vec3f& half, const Vec3f& p, const Vec3f& n) { return -Dot(half, Abs(n).Ref()) - Dot(n, p); }
static inline float LowestCorner(const ObbShape* box, const Vec3f& p, const Vec3f& n)
{
    return LowestCorner(box->box.hi, ObbShape::Rows(p - *box->pos, *box->rot), ObbShape::Rows(n, *box->rot));
}
// Raises *front to the highest of the points above the plane.
static inline void RaiseToPoints(PooledArray<Vec3f>* points, const Vec3f& p, const Vec3f& n, float* front)
{
    if (points) {
        int count = points->Count();
        for (int i = 0; i < count; i++) {
            float d = Dot(n, (At(points, i) - p).Ref());
            if (d > *front) *front = d;
        }
    }
}

// ---- Surface types ----

static inline void SetDifference(Vec3f& d, const Vec3f& a, const Vec3f& b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    d.Set(x, y, z);
}
// Surface type of the static box whose centre is nearest to the point.
static inline void GetNearestSurface(Touch* touch, const Vec3f* point, U8* surface)
{
    if (!touch) return;
    Vec3f d;
    StaticBox* box = (StaticBox*)(CollisionShape*)touch->b;
    SetDifference(d, *point, *box->pos);
    Vec3f sq = d.Ref() * d.Ref();
    float best = sq.Ref().Sum();
    *surface = box->surface;
    for (touch = touch->next; touch; touch = touch->next) {
        StaticBox* box = (StaticBox*)(CollisionShape*)touch->b;
        SetDifference(d, *point, *box->pos);
        Vec3f sq = d.Ref() * d.Ref();
        float dist = sq.Ref().Sum();
        if (dist < best) {
            best = dist;
            *surface = box->surface;
        }
    }
}

extern "C" {
// Centre and normal of the plane through the contact points; 0 if they do not define one.
int Contact__GetPlane(Contact* contact, Vec3f* point, Vec3f* normal)
{
    if (!contact) return 0;
    Vec3f points[kMaxContactPoints];
    int count;
    Vec3f axis = Contact__CollectPoints(contact, kMaxContactPoints, points, &count);
    return Points__FitPlane(count, points, &axis, point, normal) == 3;
}

// The same for a plane that contains the direction dir.
int Contact__GetPlaneEx(Contact* contact, const Vec3f* dir, Vec3f* point, Vec3f* normal)
{
    if (!contact) return 0;
    Vec3f points[kMaxContactPoints];
    int count;
    Vec3f axis = Contact__CollectPoints(contact, kMaxContactPoints, points, &count);
    return Points__FitPlaneAlongAxis(count, points, &axis, dir, point, normal) == 3;
}

// Collects up to max contact points of all touching shapes. The result is the sum of the directions that push the shapes apart.
Vec3f Contact__CollectPoints(Contact* contact, int max, Vec3f* points, S32* count)
{
    *count = 0;
    Vec3f sum(0.0f, 0.0f, 0.0f);
    for (Touch* touch = contact->touches; touch && *count < max; touch = touch->next) {
        CollisionPair* found = touch->pair;
        if (found->kind == kPairObbMesh) {
            ObbMeshPair* pair = (ObbMeshPair*)found;
            sum += *ObbMeshPair__GetNormalSum(pair);
            ContactCursor cursor;
            if (ObbMeshPair__FirstContactPoint(pair, &cursor)) {
                S32 triangle;
                while (ObbMeshPair__NextContactPoint(pair, &cursor, &triangle, &points[*count])) {
                    (*count)++;
                    if (*count >= max) return sum;
                }
            }
            PooledArray<Vec3f>* crossings = Crossings(pair);
            if (crossings) {
                int n = crossings->count;
                if (*count + n > max) n = max - *count;
                for (int i = 0; i < n; i++) points[(*count)++] = At(crossings, i);
            }
        } else if (found->kind == kPairObbObb) {
            ObbObbPair* pair = (ObbObbPair*)found;
            Vec3f axis = PushAxis(pair);
            Vec3f d = *pair->a->pos - *pair->b->pos;
            if (Dot(axis, axis) < 0.0001f) axis = d;
            if (Dot(axis, d) < 0.0f) Negate(axis);
            sum += axis;
            int n = CountPoints(pair);
            if (*count + n > max) n = max - *count;
            for (int i = 0; i < n; i++) points[(*count)++] = *GetPoint(pair, i);
        }
    }
    return sum;
}

// How far the shapes reach through the plane with the given point and normal: *back is the depth below it, *front the height above it,
// both at least 0. Of two boxes the first gives *back and the second *front, of a box and the terrain the box gives *back.
void Contact__GetDepths(Contact* contact, const Vec3f* point, const Vec3f* normal, F32* back, F32* front)
{
    const Vec3f& p = *point;
    const Vec3f& n = *normal;
    *back = 0.0f;
    *front = 0.0f;
    if (!contact) return;
    for (Touch* touch = contact->touches; touch; touch = touch->next) {
        CollisionPair* found = touch->pair;
        float lo, hi;
        if (found->kind == kPairObbMesh) {
            ObbMeshPair* pair = (ObbMeshPair*)found;
            lo = LowestCorner(pair->box, p, n);
            if (lo < *back) *back = lo;
            RaiseToPoints(Inner(pair), p, n, front);
            RaiseToPoints(Crossings(pair), p, n, front);
        } else if (found->kind == kPairObbObb) {
            ObbObbPair* pair = (ObbObbPair*)found;
            Vec3f cornerB = FrontCorner(pair->b, n);
            int inA = pair->a->Contains(cornerB);
            Vec3f cornerA = BackCorner(pair->a, n);
            int inB = pair->b->Contains(cornerA);
            if (!inA || !inB) {
                hi = -3.39e38f;
                lo = 3.39e38f;
                int count = CountPoints(pair);
                for (int i = 0; i < count; i++) {
                    float d = Dot(n, *GetPoint(pair, i) - p);
                    if (d > hi) hi = d;
                    if (d < lo) lo = d;
                }
                if (inA) hi = Dot(n, cornerB - p);
                else if (inB) lo = Dot(n, cornerA - p);
            } else {
                hi = Dot(n, cornerB - p);
                lo = Dot(n, cornerA - p);
            }
            if (lo < *back) *back = lo;
            if (hi > *front) *front = hi;
        }
    }
    *back = -*back;
}

// Surface types of both entities at the contact point, 0xFF: none.
void Contact__GetSurfaces(Contact* contact, const Vec3f* point, const Vec3f* normal, U8* surfaceA, U8* surfaceB)
{
    *surfaceA = 0xff;
    *surfaceB = 0xff;
    if (!contact) return;
    if (IsType(contact->a, kClass_Protagonist)) {
        ActorInterface* shape = (ActorInterface*)(CollisionInterface*)((CActor*)(CStageEntity*)contact->a)->collision;
        if (shape) *surfaceA = shape->ActorInterface_v11(*point, *normal, -1);
    }
    CStageEntity* b = contact->b;
    if (IsType(b, kClass_40000000)) {
        GetNearestSurface(contact->touches, point, surfaceB);
    } else if (IsType(b, kClass_Terrain)) {
        // The triangle whose centre is nearest to the point
        CollisionPair* pair = contact->touches->pair;
        MeshFaces* faces = 0;
        if (pair->kind == kPairObbMesh) faces = &((ObbMeshPair*)pair)->touching;
        if (!faces) return;
        Vec3f first;
        if (!TriangleCenter(faces, 0, &first)) return;
        Vec3f d;
        Vec3f center;
        SetDifference(d, *point, first);
        Vec3f sq = d * d;
        float best = sq.Ref().Sum();
        int nearest = 0;
        int count = faces->Count();
        for (int i = 1; i < count; i++) {
            GetTriangleCenter(&center, faces, i);
            SetDifference(d, *point, center);
            Vec3f sq = d * d;
            float dist = sq.Ref().Sum();
            if (dist < best) {
                best = dist;
                nearest = i;
            }
        }
        *surfaceB = (*faces->faces)[nearest].triangle->surface;
    } else if (IsType(b, kClass_Protagonist)) {
        ActorInterface* shape = (ActorInterface*)(CollisionInterface*)((CActor*)b)->collision;
        if (shape) *surfaceB = shape->ActorInterface_v11(*point, *normal, -1);
    }
}
}
