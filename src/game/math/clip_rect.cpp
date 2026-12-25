// Cuts a segment with a rectangle in x and z (ClipRect): one function for each pair of regions that the two ends can be in.
#include "game/functions.h"
#include "math/clip_rect.h"
#include "math/geom.h"

// The lines of the rectangle divide the plane into nine regions, numbered column + 3 * row:
//
//               x < minX   inside   x > maxX
//    z < minZ       0         1         2
//    inside         3         4         5
//    z > maxZ       6         7         8
//
// The table gClipMethods[region of a][region of b] has the function for a segment, or none if the segment cannot touch the
// rectangle. The caller passes the end with the lower region first, so a function handles both directions.
// All of them write the two ends of the part inside, outA on the side of a, and return 1, or return 0 if the segment
// misses the rectangle. y is interpolated.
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

// Region 0 to 4
int ClipRect::Clip04(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossLater(d, a, minX, minZ, outA);
    *outB = *b;
    return 1;
}

// Region 0 to 5
int ClipRect::Clip05(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, maxX, outB);
    if (!InZ(outB->z)) return 0;
    CrossLater(d, a, minX, minZ, outA);
    return 1;
}

// Region 0 to 7
int ClipRect::Clip07(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, maxZ, outB);
    if (!InX(outB->x)) return 0;
    CrossLater(d, a, minX, minZ, outA);
    return 1;
}

// Region 0 to 8
int ClipRect::Clip08(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int onZ = CrossLaterSide(d, a, minX, minZ, outA);
    if (!OnSide(outA, onZ)) return 0;
    CrossEarlier(d, a, maxX, maxZ, outB);
    return 1;
}

// Region 1 to 3
int ClipRect::Clip13(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int hit;
    CrossZ(d, a, minZ, outA);
    if (InX(outA->x)) {
        CrossX(d, a, minX, outB);
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}

// Region 1 to 4
int ClipRect::Clip14(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, minZ, outA);
    *outB = *b;
    return 1;
}

// Region 1 to 5
int ClipRect::Clip15(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int hit;
    CrossZ(d, a, minZ, outA);
    if (InX(outA->x)) {
        CrossX(d, a, maxX, outB);
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}

// Region 1 to 6
int ClipRect::Clip16(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, minZ, outA);
    if (!InX(outA->x)) return 0;
    CrossEarlier(d, a, minX, maxZ, outB);
    return 1;
}

// Region 1 to 7
int ClipRect::Clip17(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, minZ, outA);
    CrossZ(d, a, maxZ, outB);
    return 1;
}

// Region 1 to 8
int ClipRect::Clip18(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, minZ, outA);
    if (!InX(outA->x)) return 0;
    CrossEarlier(d, a, maxX, maxZ, outB);
    return 1;
}

// Region 2 to 3
int ClipRect::Clip23(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, minX, outB);
    if (!InZ(outB->z)) return 0;
    CrossLater(d, a, maxX, minZ, outA);
    return 1;
}

// Region 2 to 4
int ClipRect::Clip24(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossLater(d, a, maxX, minZ, outA);
    *outB = *b;
    return 1;
}

// Region 2 to 6
int ClipRect::Clip26(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int onZ = CrossLaterSide(d, a, maxX, minZ, outA);
    if (!OnSide(outA, onZ)) return 0;
    CrossEarlier(d, a, minX, maxZ, outB);
    return 1;
}

// Region 2 to 7
int ClipRect::Clip27(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossZ(d, a, maxZ, outB);
    if (!InX(outB->x)) return 0;
    CrossLater(d, a, maxX, minZ, outA);
    return 1;
}

// Region 3 to 4
int ClipRect::Clip34(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, minX, outA);
    *outB = *b;
    return 1;
}

// Region 3 to 5
int ClipRect::Clip35(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, minX, outA);
    CrossX(d, a, maxX, outB);
    return 1;
}

// Region 3 to 7
int ClipRect::Clip37(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int hit;
    CrossX(d, a, minX, outA);
    if (InZ(outA->z)) {
        CrossZ(d, a, maxZ, outB);
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}

// Region 3 to 8
int ClipRect::Clip38(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, minX, outA);
    if (!InZ(outA->z)) return 0;
    CrossEarlier(d, a, maxX, maxZ, outB);
    return 1;
}

// Region 4 to 4: both ends are inside
int ClipRect::Clip44(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    *outA = *a;
    *outB = *b;
    return 1;
}

// Region 4 to 5
int ClipRect::Clip45(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    *outA = *a;
    CrossX(d, a, maxX, outB);
    return 1;
}

// Region 4 to 6
int ClipRect::Clip46(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    *outA = *a;
    CrossEarlier(d, a, minX, maxZ, outB);
    return 1;
}

// Region 4 to 7
int ClipRect::Clip47(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    *outA = *a;
    CrossZ(d, a, maxZ, outB);
    return 1;
}

// Region 4 to 8
int ClipRect::Clip48(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    *outA = *a;
    CrossEarlier(d, a, maxX, maxZ, outB);
    return 1;
}

// Region 5 to 6
int ClipRect::Clip56(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    CrossX(d, a, maxX, outA);
    if (!InZ(outA->z)) return 0;
    CrossEarlier(d, a, minX, maxZ, outB);
    return 1;
}

// Region 5 to 7
int ClipRect::Clip57(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    Vec3f d;
    Copy(d, *b - *a);
    int hit;
    CrossX(d, a, maxX, outA);
    if (InZ(outA->z)) {
        CrossZ(d, a, maxZ, outB);
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}

// No code uses it. That it belongs here is a guess: it lies in front of gClipMethods and has one number for each region.
static S32 sUnusedRegionTable[9] = { 0, 1, 1, 1, 1, 1, 1, 1, 0 };

ClipRect::ClipMethod gClipMethods[9][9] = {
    { 0, 0, 0, 0, &ClipRect::Clip04,
      &ClipRect::Clip05, 0, &ClipRect::Clip07, &ClipRect::Clip08 },
    { 0, 0, 0, &ClipRect::Clip13, &ClipRect::Clip14,
      &ClipRect::Clip15, &ClipRect::Clip16, &ClipRect::Clip17, &ClipRect::Clip18 },
    { 0, 0, 0, &ClipRect::Clip23, &ClipRect::Clip24,
      0, &ClipRect::Clip26, &ClipRect::Clip27, 0 },
    { 0, &ClipRect::Clip13, &ClipRect::Clip23, 0, &ClipRect::Clip34,
      &ClipRect::Clip35, 0, &ClipRect::Clip37, &ClipRect::Clip38 },
    { &ClipRect::Clip04, &ClipRect::Clip14, &ClipRect::Clip24, &ClipRect::Clip34, &ClipRect::Clip44,
      &ClipRect::Clip45, &ClipRect::Clip46, &ClipRect::Clip47, &ClipRect::Clip48 },
    { &ClipRect::Clip05, &ClipRect::Clip15, 0, &ClipRect::Clip35, &ClipRect::Clip45,
      0, &ClipRect::Clip56, &ClipRect::Clip57, 0 },
    { 0, &ClipRect::Clip16, &ClipRect::Clip26, 0, &ClipRect::Clip46,
      &ClipRect::Clip56, 0, 0, 0 },
    { &ClipRect::Clip07, &ClipRect::Clip17, &ClipRect::Clip27, &ClipRect::Clip37, &ClipRect::Clip47,
      &ClipRect::Clip57, 0, 0, 0 },
    { &ClipRect::Clip08, &ClipRect::Clip18, 0, &ClipRect::Clip38, &ClipRect::Clip48,
      0, 0, 0, 0 },
};
