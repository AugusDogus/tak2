#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F88;              // degrees -> radians
float fn_802AB6B8(void*, void*);
float fn_8018D424(float);               // sinf
float fn_8018D25C(float);               // cosf
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}
static inline Mtx33 Mul(const Mtx33& a, const Mtx33& b) {
    Mtx33 r;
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

// Script (yaw, time, dy): move the caller to a point 50 units along its facing turned by yaw
// degrees (flattened), starting dy above its position.
extern "C" void fn_80014510(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    float yaw = fn_802AB6B8(a, b);
    float t = fn_802AB6B8(a, b);
    float dy = fn_802AB6B8(a, b);
    Vec3f p = F(Vec3f, self, 0x34);
    p.y += dy;
    Mtx33 m = F(Mtx33, self, 0x40);
    float ang = yaw * lbl_80406F88;
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    Mtx33 r;
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
    m = Mul(m, r);
    Vec3f f(m.m[6], m.m[7], m.m[8]);
    f.y = 0.0f;
    f.Normalize();
    Vec3f target = p + f * 50.0f;
    fn_80093A50(self, &target, 0, t);
}
