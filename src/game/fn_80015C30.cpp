#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F70;              // pi / 2
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
float sqrtf(float);               // sqrtf
float sinf(float);               // sinf
float cosf(float);               // cosf
}

// Script (range, height, x, y, z): arc vector from (x, y, z) towards the caller: horizontal
// distance d; returns (dx/d * h * sin(t), h * cos(t) + 1, dz/d * h * sin(t)) with
// t = d / range * pi/2 and h = 1 + height (height divided by sqrt(d) when d > 1).
extern "C" void GetGrenadeBlastLaunchVector(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    float range = ts_PopFloat(a, b);
    float h = ts_PopFloat(a, b);
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    Vec3f d = F(Vec3f, self, 0x34) - *pp;
    Vec3f* pd = &d;
    pd->y = 0.0f;
    float len = d.Length();
    if (len > 1.0f) h = h / sqrtf(len);
    float t = len / range * lbl_80406F70;
    float s = sinf(t);
    h += 1.0f;
    float c = cosf(t);
    Vec3f v(d.x / len * h * s, h * c + 1.0f, d.z / len * h * s);
    ts_PushFloat(a, b, v.x);
    ts_PushFloat(a, b, v.y);
    ts_PushFloat(a, b, v.z);
}
