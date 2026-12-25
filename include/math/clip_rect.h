#ifndef MATH_CLIP_RECT_H
#define MATH_CLIP_RECT_H

#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

// Rectangle in x and z that cuts segments. Each end is in one of nine regions; for each pair of them a table has the
// method that finds the two ends of the part inside, or none (math/clip_rect.cpp).
struct ClipRect {
    F32 minX, minZ, maxX, maxZ;

    typedef int (ClipRect::*ClipMethod)(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);

    void Set(float x0, float z0, float x1, float z1) { minX = x0; minZ = z0; maxX = x1; maxZ = z1; }
    int Region(const Vec3f& p) const
    {
        int region = 0;
        if (p.x > maxX) region = 2;
        else if (p.x > minX) region = 1;
        if (p.z > maxZ) region += 6;
        else if (p.z > minZ) region += 3;
        return region;
    }
    // Returns 0 if the segment misses the rectangle.
    int Clip(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);

    bool InX(float x) const { return x >= minX && x <= maxX; }
    bool InZ(float z) const { return z >= minZ && z <= maxZ; }
    // Whether a point on one of the lines z = minZ, z = maxZ (onZ) or x = minX, x = maxX is on the edge of the rectangle.
    bool OnSide(const Vec3f* p, int onZ) const
    {
        if (!onZ) return InZ(p->z);
        return InX(p->x);
    }

    // One for each pair of regions that a segment can connect, see math/clip_rect.cpp.
    int Clip04(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip05(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip07(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip08(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip13(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip14(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip15(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip16(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip17(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip18(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip23(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip24(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip26(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip27(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip34(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip35(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip37(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip38(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip44(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip45(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip46(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip47(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip48(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip56(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
    int Clip57(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
};
SIZE_CHECK(ClipRect, 0x10);

extern ClipRect::ClipMethod gClipMethods[9][9];

inline int ClipRect::Clip(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    int regionA = Region(*a);
    int regionB = Region(*b);
    ClipMethod method = gClipMethods[regionA][regionB];
    if (!method) return 0;
    if (regionA < regionB) return (this->*method)(a, b, outA, outB);
    return (this->*method)(b, a, outB, outA);
}

#endif
