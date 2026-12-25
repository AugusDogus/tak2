// The projection of the camera, kept for effects that work out places on the screen.
#define OWNS_802F1B10
#include "game/functions.h"
#include "math/geom.h"

// Allocated once at the start of the game with 0x24 bytes (lbl_804060D8) and never used.
struct UnusedRecord {
    S32 unk_00, unk_04;
};

extern "C" {
extern Mtx44 lbl_803E744C;              // the projection
extern F32 lbl_80406404;                // its aspect ratio,
extern F32 lbl_80406408;                // near and far distance
extern F32 lbl_8040640C;
extern F32 lbl_80406410;                // 1 / (far - near)

void Mtx44__SetPerspective(Mtx44* m, float fov, float aspect, float nearZ, float farZ);

// Constructor.
UnusedRecord* fn_802F55C8(UnusedRecord* self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    return self;
}

// Sets the projection. fov is the vertical angle in degrees.
int Projection__Set(float fov, float aspect, float nearZ, float farZ)
{
    float range = farZ - nearZ;
    lbl_80406408 = nearZ;
    lbl_8040640C = farZ;
    lbl_80406410 = 1.0f / range;
    lbl_80406404 = aspect;
    Mtx44__SetPerspective(&lbl_803E744C, fov, aspect, nearZ, farZ);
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
