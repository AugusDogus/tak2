#ifndef GAME_INLINE_SURFACE_MAP_H
#define GAME_INLINE_SURFACE_MAP_H
// The level geometry does not move, so its local space is the world.
#include "game/surface_map.h"

inline SurfaceMap::~SurfaceMap() {}
inline Vec3f SurfaceMap::WorldToLocalPoint(const Vec3f& point) { return point; }
inline Vec3f SurfaceMap::LocalToWorldPoint(const Vec3f& point) { return point; }
inline Vec3f SurfaceMap::GetPointVelocity(const Vec3f& point)
{
    Vec3f v;
    ZeroVec(v);
    return v;
}
inline Vec3f SurfaceMap::WorldToLocalDir(const Vec3f& dir) { return dir; }
inline Vec3f SurfaceMap::LocalToWorldDir(const Vec3f& dir) { return dir; }
inline int SurfaceMap::GetNewestPart() { return newestPart; }
inline void SurfaceMap::SetCurrentPart(int value) { currentPart = value; }

// Surface type of a part of the geometry; a part below 0 stands for currentPart.
inline int SurfaceMap::GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part)
{
    if (part < 0) {
        part = currentPart;
        if (part < 0) return defaultSurface;
    }
    // The table holds the parts from first to last. While the numbers run over, last is below first.
    if (ordered ? (part < first || part > last) : (part < first && part > last)) return defaultSurface;
    return table[part & 63];
}

#endif
