// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
struct Vec3f { F32 x, y, z; };
struct Decal { char pad[0x4c]; F32 f4c, f50; char name[0x20]; Vec3f up; };
extern "C" char* strcpy(char*, const char*);
extern "C" void WaterSurface__ResetLayer(void* self, Decal* d)
{
    d->f4c = 1.0f;
    d->f50 = 1.0f;
    strcpy(d->name, "DECAL");
    Vec3f* up = &d->up;
    up->x = 0.0f;
    up->y = 1.0f;
    up->z = 0.0f;
}
