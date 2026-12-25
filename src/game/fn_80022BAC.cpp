#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
float sinf(float);    // sinf
float cosf(float);    // cosf
extern float lbl_803D5278[];  // frame time
}

static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void Norm(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }

// Script (cx, cy, cz, angle, radius, tx, ty, tz, reverse): orbit step. Move the centre 0.1
// toward the target (snap when within 0.1), advance the angle by pi*dt (backwards if reverse),
// shrink the radius by 0.05 down to 0.5, place the caller on the circle and push the new
// centre, angle and radius.
extern "C" void Beeswarm__UpdateOrbit(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    float cx = ts_PopFloat(a, b);
    float cy = ts_PopFloat(a, b);
    float cz = ts_PopFloat(a, b);
    float ang = ts_PopFloat(a, b);
    float r = ts_PopFloat(a, b);
    float tx = ts_PopFloat(a, b);
    float ty = ts_PopFloat(a, b);
    float tz = ts_PopFloat(a, b);
    int rev = ts_PopInt(a, b);
    Vec3f d(tx - cx, ty - cy, tz - cz);
    if (LenSq(d) < 0.1f * 0.1f) {
        cx = tx;
        cy = ty;
        cz = tz;
    } else {
        Norm(d);
        Vec3f s = d;
        s *= 0.1f;
        cx += s.x;
        cy += s.y;
        cz += s.z;
    }
    float na;
    if (rev == 0) na = ang + lbl_803D5278[0] * 3.1415925f;
    else na = ang - lbl_803D5278[0] * 3.1415925f;
    if (r > 0.5f) r -= 0.05f;
    else r = 0.5f;
    F(Vec3f, self, 0x34).Set(sinf(na) * r + cx, cy, cosf(na) * r + cz);
    ts_PushFloat(a, b, cx);
    ts_PushFloat(a, b, cy);
    ts_PushFloat(a, b, cz);
    ts_PushFloat(a, b, na);
    ts_PushFloat(a, b, r);
}
