// The projection of the camera, kept for effects that work out places on the screen.
#include "game/functions.h"
#include "game/gfx.h"
#include "math/geom.h"

// Allocated once at the start of the game with 0x24 bytes (gUnusedRecord) and never used.
struct UnusedRecord {
    S32 unk_00, unk_04;
};

extern "C" {
// Constructor.
UnusedRecord* UnusedRecord__ctor(UnusedRecord* self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    return self;
}

// Sets the projection. fov is the vertical angle in degrees.
int Projection__Set(float fov, float aspect, float nearZ, float farZ)
{
    float range = farZ - nearZ;
    gProjectionNear = nearZ;
    gProjectionFar = farZ;
    gProjectionInvRange = 1.0f / range;
    gProjectionAspect = aspect;
    Mtx44__SetPerspective(&gProjection, fov, aspect, nearZ, farZ);
    return 1;
}

// Makes a perspective matrix that looks along -z and gives depths from -1 to 1.
void Mtx44__SetPerspective(Mtx44* m, float fov, float aspect, float nearZ, float farZ)
{
    m->SetIdentity();
    float half = Rad(fov) * 0.5f;
    float cotangent = cosf(half) / sinf(half);
    m->m[0][0] = cotangent / aspect;
    m->m[1][1] = cotangent;
    m->m[2][2] = (nearZ + farZ) / (nearZ - farZ);
    m->m[2][3] = -1.0f;
    m->m[3][2] = 2.0f * nearZ * farZ / (nearZ - farZ);
    m->m[3][3] = 0.0f;
}

}
