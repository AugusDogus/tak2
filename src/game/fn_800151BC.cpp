#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals
extern F32 lbl_80406F68, lbl_80406F6C;  // pi, 2pi
int ts_PopInt(void*, void*);
void ts_PushFloat(void*, void*, float);
float atan2f(float, float);        // atan2f
float ts_PopFloat(void*, void*);
void fn_801E1964(int, float);
extern F32 lbl_803D5278[];          // frame time
char* fn_8006687C(void*, Vec3f*, F32*);  // target near point
}
static inline float Atan2(float y, float x, float z) {
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Norm(float a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Min(float a, float b) { if (a > b) a = b; return a; }

// Script (ctrl, angle, rate): turn angle towards the target near the caller by at most
// rate * frame time; pass the new angle to ctrl (if any) and return it.
extern "C" void HomePlantmanInOnAvatar(char* a, void* b) {
    int ctrl = ts_PopInt(a, b);
    float cur = ts_PopFloat(a, b);
    float rate = ts_PopFloat(a, b);
    char* self = F(char*, a, 0xc8);
    float dt = lbl_803D5278[0];
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f* pp = &p;
    F32 dist;
    char* t = fn_8006687C(gWorld, pp, &dist);
    if (t) {
        *pp = F(Vec3f, t, 0x34);
        Vec3f d = *pp - F(Vec3f, self, 0x34);
        float ang = Atan2(d.x, d.z, 0.0f);
        float target = Norm(ang);   // unused, as in the original
        float now = Norm(cur);      // unused, as in the original
        float diff = Norm(ang - cur);
        float step = rate * dt;
        float m = Min(step, __builtin_fabsf(diff));
        if (diff < 0.0f) m = -m;
        cur += m;
        if (ctrl) fn_801E1964(ctrl, cur);
    }
    ts_PushFloat(a, b, cur);
}
