#ifndef GAME_INLINE_CAMERA_H
#define GAME_INLINE_CAMERA_H
#include "game/camera.h"
#include "game/surface_types.h"

extern "C" int FindCameraSurface(CSurfaceTable* types, const char* name, int none) asm("CSurfaceTable__FindType");

inline FCB_CollisionSphere::FCB_CollisionSphere(float r)
{
    radius = r;
    noCollide = FindCameraSurface(gSurfaces, "CamNoCollide", -1);
}
inline FCB_DoubleCollisionSphere::FCB_DoubleCollisionSphere(float r, float outer, float push) : FCB_CollisionSphere(r)
{
    outerRadius = outer;
    outerPush = push;
}

#endif
