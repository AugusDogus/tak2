// Axis-aligned boxes: growing, tests against points, boxes and spheres, transformation, debug drawing.
#include "game/functions.h"
#include "math/geom.h"

// An inverted box: the first point that is added becomes both corners.
extern "C" void AABB__SetEmpty(Aabb* box)
{
    float far = 3.39e38f;
    Vec3f hi;
    box->lo.x = far;
    box->lo.y = far;
    box->lo.z = far;
    hi.x = -far;
    hi.y = -far;
    hi.z = -far;
    box->hi = hi;
}

// Dropped by the linker of the original, which kept its constants. The code is a guess.
extern "C" int AABB__Dropped1(const Aabb* box) { return box->lo.x == 3.39e38f; }

// Grows the box to hold a point.
extern "C" void AABB__AddPoint(Aabb* box, const Vec3f* p) { box->Add(*p); }

// Grows the box to hold n points.
extern "C" void AABB__AddPoints(Aabb* box, const Vec3f* p, int n)
{
    for (int i = 0; i < n; i++, p++) box->Add(*p);
}

extern "C" int AABB__ContainsPoint(const Aabb* box, const Vec3f* p)
{
    int inside = 0;
    if (p->x >= box->lo.x && p->y >= box->lo.y && p->z >= box->lo.z) {
        const Vec3f* hi = &box->hi;
        if (p->x <= hi->x && p->y <= hi->y) inside = p->z <= hi->z;
    }
    return inside;
}

// The centre of the box.
extern "C" Vec3f AABB__GetCenter(const Aabb* box)
{
    Vec3f sum = box->lo + box->hi;
    return sum * 0.5f;
}

// Overlap test of two boxes. Writes the common part to `common` when it is given.
extern "C" int AABB__Intersect(const Aabb* a, const Aabb* b, Aabb* common)
{
    if (a->Hi().x < b->Lo().x || a->Lo().x > b->Hi().x || a->Hi().z < b->Lo().z || a->Lo().z > b->Hi().z ||
        a->Hi().y < b->Lo().y || a->Lo().y > b->Hi().y)
        return 0;
    if (common) {
        common->lo = MaxN(a->lo, b->lo).Ref();
        common->hi = MinN(a->hi, b->hi).Ref();
    }
    return 1;
}

// Overlap test of a box with the box around a sphere.
extern "C" int AABB__OverlapsSphereBounds(const Aabb* box, const Sphere* s)
{
    Vec3f lo;
    Vec3f hi;
    const Vec3f* boxHi = &box->hi;
    Vec3f* sphereLo = &lo;
    float r = s->radius;
    hi.x = s->center.x + r;
    hi.y = s->center.y + r;
    lo.x = s->center.x - r;
    lo.y = s->center.y - r;
    lo.z = s->center.z - r;
    hi.z = s->center.z + r;
    if (box->hi.x < lo.x) return 0;
    if (box->lo.x > hi.x) return 0;
    if (boxHi->z < sphereLo->z) return 0;
    if (box->lo.z > hi.z) return 0;
    if (boxHi->y < sphereLo->y) return 0;
    return box->lo.y <= hi.y;
}

// A pointer in a class of its own: the order of the loads depends on it.
struct Vec3Ptr {
    const Vec3f* p;
    Vec3Ptr(const Vec3f* q) : p(q) {}
    const Vec3f* operator->() const { return p; }
};

// The box around a transformed box. Bug: of the eight corners, (lo, hi, lo) and (hi, hi, lo) are left out
// (x, y, z), while (lo, lo, hi) and (hi, lo, hi) are added twice. The result can be too small.
extern "C" void AABB__Transform(const Aabb* box, Aabb* out, const Mtx44* mtx)
{
    AABB__SetEmpty(out);
    Vec3Ptr hi(&box->hi);
    Vec3f corner = box->lo;
    Vec3f* c = &corner;
    Vec3f p;
    p = mtx->Transform(corner); AABB__AddPoint(out, &p);
    c->z = hi->z;
    p = mtx->Transform(corner); AABB__AddPoint(out, &p);
    c->y = box->lo.y; c->z = hi->z;
    p = mtx->Transform(corner); AABB__AddPoint(out, &p);
    c->y = hi->y;
    p = mtx->Transform(corner); AABB__AddPoint(out, &p);
    corner.Set(hi->x, box->lo.y, box->lo.z);
    p = mtx->Transform(corner); AABB__AddPoint(out, &p);
    c->z = hi->z;
    p = mtx->Transform(corner); AABB__AddPoint(out, &p);
    c->y = box->lo.y; c->z = hi->z;
    p = mtx->Transform(corner); AABB__AddPoint(out, &p);
    c->y = hi->y;
    p = mtx->Transform(corner); AABB__AddPoint(out, &p);
}

// The pointer, or null when it is not wanted.
static inline const Vec3f* Wanted(const Vec3f* p, bool on) { return on ? p : 0; }

// Draws the twelve edges of the box as debug lines.
extern "C" void AABB__DebugDraw(const Aabb* box)
{
    const int color = kDebugWhite;
    Vec3f c[8];
    const Vec3f* hi = Wanted(&box->hi, true);
    c[0] = box->lo;
    c[1] = c[0];
    c[1].z = hi->z;
    c[2] = c[1];
    c[2].y = hi->y;
    c[3] = c[2];
    c[3].z = box->lo.z;
    c[4] = box->lo;
    c[4].x = hi->x;
    c[5] = c[4];
    c[5].z = hi->z;
    c[6] = c[5];
    c[6].y = hi->y;
    c[7] = c[6];
    c[7].z = box->lo.z;
    DebugDraw__Line_801BDA74(c[0], c[1], color);
    DebugDraw__Line_801BDA74(c[1], c[2], color);
    DebugDraw__Line_801BDA74(c[2], c[3], color);
    DebugDraw__Line_801BDA74(c[3], c[0], color);
    DebugDraw__Line_801BDA74(c[4], c[5], color);
    DebugDraw__Line_801BDA74(c[5], c[6], color);
    DebugDraw__Line_801BDA74(c[6], c[7], color);
    DebugDraw__Line_801BDA74(c[7], c[4], color);
    DebugDraw__Line_801BDA74(c[0], c[4], color);
    DebugDraw__Line_801BDA74(c[1], c[5], color);
    DebugDraw__Line_801BDA74(c[2], c[6], color);
    DebugDraw__Line_801BDA74(c[3], c[7], color);
}
