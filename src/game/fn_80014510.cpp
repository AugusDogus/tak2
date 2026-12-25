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
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    // *this = *this * r
    void Mul(const M33& r) {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};

// Script (yaw, time, dy): move the caller to a point 50 units along its facing turned by yaw
// degrees (flattened), starting dy above its position.
extern "C" void fn_80014510(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    float yaw = fn_802AB6B8(a, b);
    float time = fn_802AB6B8(a, b);
    float dy = fn_802AB6B8(a, b);
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f& rp = p;
    rp.y += dy;
    M33 m = F(M33, self, 0x40);
    {
        M33 t;
        M33& r = t;
        r.SetRotY(yaw * lbl_80406F88);
        m.Mul(r);
    }
    Vec3f f = m.Fwd();
    Vec3f& rf = f;
    rf.y = 0.0f;
    f.Normalize();
    Vec3f target = p + f * 50.0f;
    fn_80093A50(self, &target, 0, time);
}
