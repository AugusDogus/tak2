#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
// 3x3 rotation matrix, proved by fn_802177D0 (rotate X, then multiply by a rotation about Y). Needs port/types.h, math/vec.h.
extern "C" float fn_8018D424(float);   // sinf
extern "C" float fn_8018D25C(float);   // cosf
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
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
};
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Pad {
    char p0[0x9c]; F32 axes[4]; char pac[0xdc - 0xac]; S32 on;
    float Axis(int i) { if (on) return axes[i]; return 0.0f; }
};
struct Mgr { VS8(a) VS2(b) virtual Pad* GetPad(int port); };
struct LinkCamera {
    char p0[0x24];
    F32 yaw, pitch, minPitch, maxPitch, height;
    S32 port;
    Vec3f offset, eye, target;
};
extern "C" {
extern GP(Mgr) lbl_804055C4;
extern F32 lbl_803D5278[];
extern Vec3f lbl_803D6148;
int fn_80217BAC(LinkCamera*, Vec3f*);  // out a2=3
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, void*);  // in a1=3 a2=3
}
// Turns the camera with the stick, places the eye around the target and builds the view matrix.
extern "C" void fn_802177D0(LinkCamera* o, void* out)
{
    if (o->port != -1) {
        Pad* p = lbl_804055C4->GetPad(o->port);
        float x = p->Axis(2);
        float y = p->Axis(3);
        float dt = lbl_803D5278[0];
        o->pitch += y * dt;
        if (o->pitch < o->minPitch) o->pitch = o->minPitch;
        if (o->pitch > o->maxPitch) o->pitch = o->maxPitch;
        o->yaw += x * dt;
    }
    Vec3f target;
    fn_80217BAC(o, &target);
    M33 m;
    m.SetRotX(-o->pitch);
    {
        M33 turn;
        M33& r = turn;
        r.SetRotY(o->yaw);
        m.Mul(r);
    }
    Vec3f v = o->offset * m;
    v *= 5.0f;
    Vec3f eye = target + v;
    fn_8021428C(&eye, &target, &lbl_803D6148, out);
    o->eye = eye;
    o->target = target;
}
