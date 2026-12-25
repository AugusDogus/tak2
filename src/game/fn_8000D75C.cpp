#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D5278[];          // frame time
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F70, lbl_80406F88;   // pi, 2pi, pi/2, deg
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
float atan2f(float, float);
float sinf(float);
float cosf(float);
void fn_80205680(void*, float);
}
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (!(y <= z)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline float Norm(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Deg(float d) { return lbl_80406F88 * d; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float X(const Vec3f& v) { return v.x; }
static inline Vec3f& Pos(char* o) { return F(Vec3f, o, 0x34); }

// Script: orbit the caller around (arg1, arg2) at radius sqrt(arg3), moving round towards
// object arg0; returns whether it is still more than the tolerance angle away from it.
extern "C" void Frog__RunAlongCircle(char* a, void* b) {
    char* o = ts_PopInt(a, b);
    Vec3f c;
    c.x = ts_PopFloat(a, b);

    Vec3f& rc = c;
    rc.y = 3.39e38f;
    rc.z = ts_PopFloat(a, b);
    float R = sqrtf(ts_PopFloat(a, b));
    char* self = F(char*, a, 0xc8);
    Vec3f d = Pos(self) - c;
    float r = sqrtf(d.x * d.x + d.z * d.z);
    // ease the radius towards R
    if (!(r >= R)) {
        r += lbl_803D5278[0];
        r = Min(r, R);
    } else {
        r -= lbl_803D5278[0];
        r = Max(r, R);
    }
    float step = lbl_803D5278[0] * lbl_80406F6C * (3.2f / (lbl_80406F68 * 2.0f * R));
    float target = Atan2(Pos(o).x - c.x, Pos(o).z - Z(c));
    float ang = Atan2(Pos(self).x - c.x, Pos(self).z - Z(c));
    float heading;
    if (!(Norm(ang - target) >= 0.0f)) {
        ang = Norm(ang - step);
        heading = ang - lbl_80406F70;
    } else {
        ang = Norm(ang + step);
        heading = ang + lbl_80406F70;
    }
    Pos(self).x = X(c) + r * sinf(ang);
    Pos(self).z = Z(c) + r * cosf(ang);
    fn_80205680(self, heading);
    int far = 0;
    if (!(__builtin_fabsf(Norm(ang - target)) <= Deg(150.0f))) far = 1;
    ts_PushInt(a, b, far);
}
