// The culling test of a sphere and a box against a given frustum.
#define OWNS_802720D4
#include "game/functions.h"
#include "game/camera.h"

extern "C" {
int TestCurrentFrustum(const Sphere* sphere, const Aabb* box, U8* crossed, int unused, int sky) asm("Frustum__IsSphereAndAABBVisible");

// Makes the frustum the current one and tests the sphere and the box against it.
int Frustum__TestSphereAndAABBIn(Frustum* frustum, const Sphere* sphere, const Aabb* box, U8* crossed, int unused,
                                 int sky) {
    Frustum__SetCurrent(frustum);
    return TestCurrentFrustum(sphere, box, crossed, unused, sky);
}
}
