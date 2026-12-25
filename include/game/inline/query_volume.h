#ifndef GAME_INLINE_QUERY_VOLUME_H
#define GAME_INLINE_QUERY_VOLUME_H
// The volumes in which the queries for a box and a sphere look for entities.
#include "game/collision.h"
#include "game/entity.h"

// Matrix that scales by a vector.
struct VolumeScale : Mtx33 {
    VolumeScale(const Vec3f& s) { SetDiag(s.x, s.y, s.z); }
};

// The rectangle around a box; it reaches as far along an axis as the lengths of its three half axes along it.
static inline int SetRect(StageVolume* out, const ObbShape& box)
{
    out->kind = 0;
    RectXZ& rect = out->rect;
    float reach = (Abs(box.rot->Col(0)) * VolumeScale(Vec3f(box.Half()))).Ref().Sum();
    rect.minX = box.pos->x - reach;
    rect.maxX = box.pos->x + reach;
    reach = (Abs(box.rot->Col(2)) * VolumeScale(Vec3f(box.Half()))).Ref().Sum();
    rect.minZ = box.pos->z - reach;
    rect.maxZ = box.pos->z + reach;
    return 1;
}

static inline void SetCube(StageVolume* out, const Vec3f& center, float half)
{
    out->box.lo = center - half;
    out->box.hi = center + half;
}

// A box around the sphere, larger than needed by the square root of 2.
static inline int SetBox(StageVolume* out, const SphereShape& sphere)
{
    out->kind = StageVolume::kBox;
    SetCube(out, sphere.center, sphere.radius * kSqrt2);
    return 1;
}

#endif
