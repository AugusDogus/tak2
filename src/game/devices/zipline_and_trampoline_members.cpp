// Short members of CZipline, and the frame of the platform of CTrampoline as its ActorInterface gives it out.
#include "game/functions.h"
#include "game/devices.h"
#include "math/geom.h"

#ifndef WHOLE_UNIT       // there they are inline in the headers
CZipline::~CZipline() {}

void CZipline::UpdateModel() { forceFirstFrame = 0; }

CTrampoline::~CTrampoline() {}

// World to local.
Vec3f CTrampoline::WorldToLocalPoint(const Vec3f& point) { return worldFrame * (point - worldAnchor); }

// Local to world.
Vec3f CTrampoline::LocalToWorldPoint(const Vec3f& point) { return worldAnchor + point * worldFrame; }

Vec3f CTrampoline::WorldToLocalDir(const Vec3f& dir) { return worldFrame * dir; }

Vec3f CTrampoline::LocalToWorldDir(const Vec3f& dir) { return dir * worldFrame; }

// Velocity at a point of the world: that of the platform and of its turning.
Vec3f CTrampoline::GetPointVelocity(const Vec3f& point)
{
    return worldVelocity + Cross(worldAnchor - point, angVel * rot);
}
#endif
