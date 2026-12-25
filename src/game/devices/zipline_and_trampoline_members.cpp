// Short members of CZipline, and the frame of the platform of CTrampoline as its ActorInterface gives it out.
#include "game/functions.h"
#include "game/devices.h"
#include "game/unit.h"
#include "math/geom.h"

UNIT_INLINE CZipline::~CZipline() {}

UNIT_INLINE void CZipline::UpdateModel() { forceFirstFrame = 0; }

UNIT_INLINE CTrampoline::~CTrampoline() {}

// World to local.
UNIT_INLINE Vec3f CTrampoline::WorldToLocalPoint(const Vec3f& point) { return worldFrame * (point - worldAnchor); }

// Local to world.
UNIT_INLINE Vec3f CTrampoline::LocalToWorldPoint(const Vec3f& point) { return worldAnchor + point * worldFrame; }

UNIT_INLINE Vec3f CTrampoline::WorldToLocalDir(const Vec3f& dir) { return worldFrame * dir; }

UNIT_INLINE Vec3f CTrampoline::LocalToWorldDir(const Vec3f& dir) { return dir * worldFrame; }

// Velocity at a point of the world: that of the platform and of its turning.
UNIT_INLINE Vec3f CTrampoline::GetPointVelocity(const Vec3f& point)
{
    return worldVelocity + Cross(worldAnchor - point, angVel * rot);
}
