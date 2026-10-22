#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F70;              // pi / 2
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
float fn_8018CF54(float);               // sqrtf
float fn_8018D424(float);               // sinf
float fn_8018D25C(float);               // cosf
}

// Script (range, height, x, y, z): arc vector from (x, y, z) towards the caller: horizontal
// distance d; returns (dx/d * h * sin(t), h * cos(t) + 1, dz/d * h * sin(t)) with
// t = d / range * pi/2 and h = 1 + height (height divided by sqrt(d) when d > 1).
extern "C" void fn_80015C30(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    float range = fn_802AB6B8(a, b);
    float h = fn_802AB6B8(a, b);
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = fn_802AB6B8(a, b);
    pp->y = fn_802AB6B8(a, b);
    pp->z = fn_802AB6B8(a, b);
    Vec3f d = F(Vec3f, self, 0x34) - *pp;
    Vec3f* pd = &d;
    pd->y = 0.0f;
    float len = d.Length();
    if (len > 1.0f) h = h / fn_8018CF54(len);
    float t = len / range * lbl_80406F70;
    float s = fn_8018D424(t);
    h += 1.0f;
    float c = fn_8018D25C(t);
    Vec3f v(d.x / len * h * s, h * c + 1.0f, d.z / len * h * s);
    fn_802AB5A4(a, b, v.x);
    fn_802AB5A4(a, b, v.y);
    fn_802AB5A4(a, b, v.z);
}
