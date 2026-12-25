// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
extern "C" { extern Vec3f lbl_803D3C40; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Returns the difference by value, like Vec3f::operator+=
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
struct Body {
    U8 pad000[0x19c];
    F32 mass;      // 0x19c
    U8 pad1a0[4];
    Mtx33 inertia; // 0x1a4
    U8 pad1c8[0x33c - 0x1c8];
    F32 damping;   // 0x33c
    F32 energy;    // 0x340
};
// Take the body's pending energy loss out of its velocity v (upward part first) and its angular velocity w.
extern "C" int fn_801B1874(Body* p, Vec3f& v, Vec3f& w)
{
    if (!(p->damping >= 0.01f)) {
        p->energy = 0.0f;
        return 0;
    }
    if (!(p->energy > 0.0f)) {
        p->energy = 0.0f;
        return 0;
    }
    float e;
    float up = Dot(v, lbl_803D3C40);
    if (!(up <= 0.0f)) {
        e = 0.5f * p->mass * up * up;
        if (!(e < p->energy)) {
            v -= lbl_803D3C40 * (up - fn_8018CF54(2.0f * (e - p->energy) / p->mass));
            p->energy = 0.0f;
            return 1;
        }
        v -= lbl_803D3C40 * up;
        p->energy -= e;
    }
    e = 0.5f * (p->mass * Dot(v, v) + Dot(w, w * p->inertia));
    if (!(e < p->energy)) {
        float s = fn_8018CF54((e - p->energy) / e);
        v *= s;
        w *= s;
    } else {
        Zero(v);
        Zero(w);
    }
    p->energy = 0.0f;
    return 1;
}
