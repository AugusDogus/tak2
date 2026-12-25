#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
void ts_PushInt(void*, void*, int);
}
static inline float DistXZ2(const Vec3f& a, const Vec3f& b) { Vec3f d = a - b; return d.x * d.x + d.z * d.z; }

// Script: approach point for the caller towards object arg0, kept outside the circle
// (centre arg1/arg2 in x/z, squared radius arg3). Returns x, z, and whether it was pushed out.
extern "C" void Boar__CheckFollowStink(char* a, void* b) {
    char* o = ts_PopInt(a, b);
    int pushed = 0;
    Vec3f c(0.0f, 0.0f, 0.0f);
    Vec3f& pc = c;
    pc.x = ts_PopFloat(a, b);
    pc.z = ts_PopFloat(a, b);
    float r2 = ts_PopFloat(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f p;
    Vec3f d = F(Vec3f, o, 0x34) - F(Vec3f, self, 0x34);
    if (!(d.x * d.x + d.z * d.z >= 0.1f * 0.1f)) {
        p = F(Vec3f, o, 0x34);
    } else {
        d.Normalize();
        d *= 0.1f;
        p = F(Vec3f, self, 0x34) + d;
    }
    if (!(DistXZ2(p, c) >= r2)) {
        p = F(Vec3f, self, 0x34);
        pushed = 1;
        if (!(DistXZ2(F(Vec3f, self, 0x34), c) <= r2 * (0.95f * 0.95f))) {
            d = c - F(Vec3f, self, 0x34);
            d.Normalize();
            d *= 0.5f;
            p += d;
        }
    }
    ts_PushFloat(a, b, p.x);
    ts_PushFloat(a, b, p.z);
    ts_PushInt(a, b, pushed);
}
