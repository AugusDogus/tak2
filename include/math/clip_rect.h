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
};
SIZE_CHECK(ClipRect, 0x10);

extern ClipRect::ClipMethod lbl_803A6C10[9][9];

inline int ClipRect::Clip(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    int regionA = Region(*a);
    int regionB = Region(*b);
    ClipMethod method = lbl_803A6C10[regionA][regionB];
    if (!method) return 0;
    if (regionA < regionB) return (this->*method)(a, b, outA, outB);
    return (this->*method)(b, a, outB, outA);
}

#endif
