#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern S32 lbl_803D5298[];
extern GP(char) gWorld;            // game globals
int fn_80066B3C(void*);
int fn_800EC160(void*);
float atanf(float);                // atan
float cosf(float);                // cos
float sinf(float);                // sin
float tanf(float);                // tan
}
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotY(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
};
static inline M33 Mul(const M33& a, const M33& b) {
    M33 r;
    r.m[0] = a.m[0] * b.m[0] + a.m[1] * b.m[3] + a.m[2] * b.m[6];
    r.m[1] = a.m[0] * b.m[1] + a.m[1] * b.m[4] + a.m[2] * b.m[7];
    r.m[2] = a.m[0] * b.m[2] + a.m[1] * b.m[5] + a.m[2] * b.m[8];
    r.m[3] = a.m[3] * b.m[0] + a.m[4] * b.m[3] + a.m[5] * b.m[6];
    r.m[4] = a.m[3] * b.m[1] + a.m[4] * b.m[4] + a.m[5] * b.m[7];
    r.m[5] = a.m[3] * b.m[2] + a.m[4] * b.m[5] + a.m[5] * b.m[8];
    r.m[6] = a.m[6] * b.m[0] + a.m[7] * b.m[3] + a.m[8] * b.m[6];
    r.m[7] = a.m[6] * b.m[1] + a.m[7] * b.m[4] + a.m[8] * b.m[7];
    r.m[8] = a.m[6] * b.m[2] + a.m[7] * b.m[5] + a.m[8] * b.m[8];
    return r;
}
struct Wheel { char p0[0x58]; M33 rot; char p7c[0x8ac - 0x7c]; void SetRot(const M33& m) { rot = m; fn_800EC160(this); } };
struct Cata {
    char p0[0x64]; Vec3f vel; char p70[0x430 - 0x70]; S32 steering; char p434[0x490 - 0x434]; F32 steerRate;
    char p494[0x578 - 0x494]; F32 speedSq; F32 steer; char p580[0x5cc - 0x580];
    Wheel wheels[2][2];     // 0x5cc
    char p287c[0x2880 - 0x287c];
    M33 mount[2];           // 0x2880
};
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Clamp(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
// Steering squeeze with speed: the angle w = steer * (rate / clamp(speed^2 * 0.03, 1, 10)) is turned into a
// yaw a = atan(m00 * tan(w)) and the mounts of the two front wheels are rotated by it, each followed by an update
// of the wheel.
extern "C" void fn_800E62BC(Cata* o)
{
    if (!lbl_803D5298[0]) return;
    float w = 0.0f;
    if (o->steering && fn_80066B3C(gWorld)) {
        o->speedSq = LenSq(o->vel);
        w = o->steer * (o->steerRate / Clamp(o->speedSq * 0.03f, 1.0f, 10.0f));
    }
    float a = atanf(o->mount[0].m[0] * tanf(w));
    M33 r;
    r.SetRotY(a);
    o->wheels[0][0].SetRot(Mul(r, o->mount[0]));
    o->wheels[0][1].SetRot(Mul(r, o->mount[1]));
}
