#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals
extern F32 lbl_80406F68, lbl_80406F6C;  // pi, 2pi
extern F32 lbl_803466E4[], lbl_803466E8[], lbl_803466EC[], lbl_803466F0[];  // 0, 0.5, 1000, -1000
int ts_PopInt(void*, void*);
void ts_PushFloat(void*, void*, float);
float atan2f(float, float);        // atan2f
char* fn_8006687C(void*, Vec3f*, F32*);  // target near point
}
static inline float Atan2(float y, float x, float z) {
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_803466E8[0];
        return -lbl_80406F68 * lbl_803466E8[0];
    }
    return atan2f(y, x);
}
static inline float Sane(float a) {
    if (a > lbl_803466EC[0] || !(a >= lbl_803466F0[0])) a = lbl_803466E4[0];
    return a;
}
static inline float WrapPi(float a) {
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Script (unused int): computes the heading to the target near the caller but returns 0
// (the computed angle is discarded, as in the original).
extern "C" void PlantminiGetHeading(char* a, void* b) {
    ts_PopInt(a, b);
    char* self = F(char*, a, 0xc8);
    float r = lbl_803466E4[0];
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f* pp = &p;
    F32 dist;
    char* t = fn_8006687C(gWorld, pp, &dist);
    if (t) {
        *pp = F(Vec3f, t, 0x34);
        Vec3f d = *pp - F(Vec3f, self, 0x34);
        float ang = WrapPi(Sane(Atan2(d.x, d.z, r)));
    }
    ts_PushFloat(a, b, r);
}
