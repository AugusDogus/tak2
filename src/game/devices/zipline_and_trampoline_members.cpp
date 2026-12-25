// Short members of CZipline, and the frame of the platform of CTrampoline as its ActorInterface gives it out.
#define OWNS_80182D00
#include "game/functions.h"
#include "game/devices.h"
#include "math/geom.h"

CZipline::~CZipline() {}

void CZipline::Actor_v12() { forceFirstFrame = 0; }

CTrampoline::~CTrampoline() {}

// World to local.
Vec3f CTrampoline::ActorInterface_v06(const Vec3f& point) { return worldFrame * (point - worldAnchor); }

// Local to world.
Vec3f CTrampoline::ActorInterface_v07(const Vec3f& point) { return worldAnchor + point * worldFrame; }

Vec3f CTrampoline::ActorInterface_v09(const Vec3f& dir) { return worldFrame * dir; }

Vec3f CTrampoline::ActorInterface_v10(const Vec3f& dir) { return dir * worldFrame; }

// Velocity at a point of the world: that of the platform and of its turning.
Vec3f CTrampoline::ActorInterface_v08(const Vec3f& point)
{
    return worldVelocity + Cross(worldAnchor - point, angVel * rot);
}
