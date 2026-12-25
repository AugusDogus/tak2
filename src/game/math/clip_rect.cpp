// Cuts a segment with a rectangle in x and z (ClipRect): one function for each pair of regions that the two ends can be in.
#define OWNS_801C6F7C
#include "game/functions.h"
#include "math/geom.h"

// The lines of the rectangle divide the plane into nine regions, numbered column + 3 * row:
//
//               x < minX   inside   x > maxX
//    z < minZ       0         1         2
//    inside         3         4         5
//    z > maxZ       6         7         8
//
// The table lbl_803A6C10[region of a][region of b] has the function for a segment, or none if the segment cannot touch the
// rectangle. The caller passes the end with the lower region first, so a function handles both directions.
// All of them write the two ends of the part inside, outA on the side of a, and return 1, or return 0 if the segment
// misses the rectangle. y is interpolated.
struct ClipRect {
    F32 minX, minZ, maxX, maxZ;
};
SIZE_CHECK(ClipRect, 0x10);

// Member by member: the code uses y and z from registers.
static inline void Copy(Vec3f& to, const Vec3f& from) { to.x = from.x; to.y = from.y; to.z = from.z; }

// The point where the line through a with the direction d has this x or z.
static inline void CrossX(const Vec3f& d, const Vec3f* a, float x, Vec3f* out)
{
    float t = (x - a->x) / d.x;
    out->Set(x, d.y * t + a->y, d.z * t + a->z);
}
static inline void CrossZ(const Vec3f& d, const Vec3f* a, float z, Vec3f* out)
{
    float t = (z - a->z) / d.z;
    out->Set(d.x * t + a->x, d.y * t + a->y, z);
}
// The later or the earlier of these two points.
static inline void CrossLater(const Vec3f& d, const Vec3f* a, float x, float z, Vec3f* out)
{
    float tx = (x - a->x) / d.x;
    float tz = (z - a->z) / d.z;
    if (tx > tz) out->Set(x, d.y * tx + a->y, d.z * tx + a->z);
    else out->Set(d.x * tz + a->x, d.y * tz + a->y, z);
}
static inline void CrossEarlier(const Vec3f& d, const Vec3f* a, float x, float z, Vec3f* out)
{
    float tx = (x - a->x) / d.x;
    float tz = (z - a->z) / d.z;
    if (tx < tz) out->Set(x, d.y * tx + a->y, d.z * tx + a->z);
    else out->Set(d.x * tz + a->x, d.y * tz + a->y, z);
}
// CrossLater that tells which side the point is on: 1 for z, 0 for x.
static inline int CrossLaterSide(const Vec3f& d, const Vec3f* a, float x, float z, Vec3f* out)
{
    float tx = (x - a->x) / d.x;
    float tz = (z - a->z) / d.z;
    if (tx > tz) {
        out->Set(x, d.y * tx + a->y, d.z * tx + a->z);
        return 0;
    }
    out->Set(d.x * tz + a->x, d.y * tz + a->y, z);
    return 1;
}

static inline bool InX(const ClipRect* rect, float x) { return x >= rect->minX && x <= rect->maxX; }
static inline bool InZ(const ClipRect* rect, float z) { return z >= rect->minZ && z <= rect->maxZ; }
static inline bool OnSide(const ClipRect* rect, const Vec3f* p, int onZ)
{
    if (!onZ) return InZ(rect, p->z);
    return InX(rect, p->x);
}

// Region 0 to 4
extern "C" int ClipRect__Clip04(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossLater(d, a, rect->minX, rect->minZ, outA);
    *outB = *b;
    return 1;
}

// Region 0 to 5
extern "C" int ClipRect__Clip05(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, rect->maxX, outB);
    if (!InZ(rect, outB->z)) return 0;
    CrossLater(d, a, rect->minX, rect->minZ, outA);
    return 1;
}

// Region 0 to 7
extern "C" int ClipRect__Clip07(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, rect->maxZ, outB);
    if (!InX(rect, outB->x)) return 0;
    CrossLater(d, a, rect->minX, rect->minZ, outA);
    return 1;
}

// Region 0 to 8
extern "C" int ClipRect__Clip08(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int onZ = CrossLaterSide(d, a, rect->minX, rect->minZ, outA);
    if (!OnSide(rect, outA, onZ)) return 0;
    CrossEarlier(d, a, rect->maxX, rect->maxZ, outB);
    return 1;
}

// Region 1 to 3
extern "C" int ClipRect__Clip13(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int hit;
    CrossZ(d, a, rect->minZ, outA);
    if (InX(rect, outA->x)) {
        CrossX(d, a, rect->minX, outB);
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}

// Region 1 to 4
extern "C" int ClipRect__Clip14(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, rect->minZ, outA);
    *outB = *b;
    return 1;
}

// Region 1 to 5
extern "C" int ClipRect__Clip15(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int hit;
    CrossZ(d, a, rect->minZ, outA);
    if (InX(rect, outA->x)) {
        CrossX(d, a, rect->maxX, outB);
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}

// Region 1 to 6
extern "C" int ClipRect__Clip16(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, rect->minZ, outA);
    if (!InX(rect, outA->x)) return 0;
    CrossEarlier(d, a, rect->minX, rect->maxZ, outB);
    return 1;
}

// Region 1 to 7
extern "C" int ClipRect__Clip17(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, rect->minZ, outA);
    CrossZ(d, a, rect->maxZ, outB);
    return 1;
}

// Region 1 to 8
extern "C" int ClipRect__Clip18(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, rect->minZ, outA);
    if (!InX(rect, outA->x)) return 0;
    CrossEarlier(d, a, rect->maxX, rect->maxZ, outB);
    return 1;
}

// Region 2 to 3
extern "C" int ClipRect__Clip23(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, rect->minX, outB);
    if (!InZ(rect, outB->z)) return 0;
    CrossLater(d, a, rect->maxX, rect->minZ, outA);
    return 1;
}

// Region 2 to 4
extern "C" int ClipRect__Clip24(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossLater(d, a, rect->maxX, rect->minZ, outA);
    *outB = *b;
    return 1;
}

// Region 2 to 6
extern "C" int ClipRect__Clip26(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int onZ = CrossLaterSide(d, a, rect->maxX, rect->minZ, outA);
    if (!OnSide(rect, outA, onZ)) return 0;
    CrossEarlier(d, a, rect->minX, rect->maxZ, outB);
    return 1;
}

// Region 2 to 7
extern "C" int ClipRect__Clip27(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, rect->maxZ, outB);
    if (!InX(rect, outB->x)) return 0;
    CrossLater(d, a, rect->maxX, rect->minZ, outA);
    return 1;
}

// Region 3 to 4
extern "C" int ClipRect__Clip34(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, rect->minX, outA);
    *outB = *b;
    return 1;
}

// Region 3 to 5
extern "C" int ClipRect__Clip35(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, rect->minX, outA);
    CrossX(d, a, rect->maxX, outB);
    return 1;
}

// Region 3 to 7
extern "C" int ClipRect__Clip37(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int hit;
    CrossX(d, a, rect->minX, outA);
    if (InZ(rect, outA->z)) {
        CrossZ(d, a, rect->maxZ, outB);
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}

// Region 3 to 8
extern "C" int ClipRect__Clip38(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, rect->minX, outA);
    if (!InZ(rect, outA->z)) return 0;
    CrossEarlier(d, a, rect->maxX, rect->maxZ, outB);
    return 1;
}

// Region 4 to 4: both ends are inside
extern "C" int ClipRect__Clip44(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    *outA = *a;
    *outB = *b;
    return 1;
}

// Region 4 to 5
extern "C" int ClipRect__Clip45(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    *outA = *a;
    CrossX(d, a, rect->maxX, outB);
    return 1;
}

// Region 4 to 6
extern "C" int ClipRect__Clip46(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    *outA = *a;
    CrossEarlier(d, a, rect->minX, rect->maxZ, outB);
    return 1;
}

// Region 4 to 7
extern "C" int ClipRect__Clip47(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    *outA = *a;
    CrossZ(d, a, rect->maxZ, outB);
    return 1;
}

// Region 4 to 8
extern "C" int ClipRect__Clip48(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    *outA = *a;
    CrossEarlier(d, a, rect->maxX, rect->maxZ, outB);
    return 1;
}

// Region 5 to 6
extern "C" int ClipRect__Clip56(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, rect->maxX, outA);
    if (!InZ(rect, outA->z)) return 0;
    CrossEarlier(d, a, rect->minX, rect->maxZ, outB);
    return 1;
}

// Region 5 to 7
extern "C" int ClipRect__Clip57(const ClipRect* rect, const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int hit;
    CrossX(d, a, rect->maxX, outA);
    if (InZ(rect, outA->z)) {
        CrossZ(d, a, rect->maxZ, outB);
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}
