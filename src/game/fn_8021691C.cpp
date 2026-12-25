#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018D424(float);
float fn_8018D25C(float);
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
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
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
        PORT_TEMP0(M33, t);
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
#include "game/vtab.h"
static inline Vec3f Row0(const M33& m) { return Vec3f(m.m[0], m.m[1], m.m[2]); }
static inline Vec3f Row2(const M33& m) { return Vec3f(m.m[6], m.m[7], m.m[8]); }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
struct Text { char p0[0x1ec]; };
struct FreeCamera {
    char p0[0xc];
    VS5(s) virtual void Read(float* side, float* ahead, float* up, float* pitch, float* yaw);
};
struct FreeCam : FreeCamera {
    S32 pad10;
    Vec3f pos;
    F32 pitch, yaw, moveSpeed, turnSpeed;
    Text posText, focusText;
    S32 showText;
};
extern "C" {
extern U32 lbl_803D5268[];      // frame time in ms
extern F32 lbl_80406F88;        // degrees to radians
extern Vec3f lbl_803D6148;      // world up
int fn_8018E650(char*, const char*, ...);
void fn_802D7018(Text*, const char*);
void fn_802D2A60(Text*);
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, void*);
}
// Free camera: turns with the stick, moves along its own axes, builds the view matrix and shows position and focus.
extern "C" void fn_8021691C(FreeCam* o, void* out)
{
    float dt = (float)lbl_803D5268[0] * 0.001f;
    float ma, ms, mu, tp, ty;
    o->Read(&ma, &ms, &mu, &tp, &ty);
    float sa = dt * (o->moveSpeed * ma);
    float ss = dt * (o->moveSpeed * ms);
    float su = dt * (o->moveSpeed * mu);
    float dy = dt * (o->turnSpeed * ty);
    o->pitch += dt * (o->turnSpeed * tp);
    if (!(o->pitch <= 89.9f)) o->pitch = 89.9f;
    if (!(o->pitch >= -89.9f)) o->pitch = -89.9f;
    o->yaw += dy;
    M33 a;
    M33& rx = a;
    rx.SetRotX(o->pitch * lbl_80406F88);
    M33 ry;
    ry.SetRotY(o->yaw * lbl_80406F88);
    Vec3f at;
    at = Row2(rx);
    at = at * ry;
    Vec3f side, ahead;
    ahead = at;
    side = Row0(ry);
    side *= ss;
    ahead *= sa;
    Vec3f up;
    {
        Vec3f r, u, f;
        r = Row0(ry);
        f = Row2(rx);
        f = f * ry;
        u = Cross(r, f);
        NormFast(u);
        up = u;
        up *= -su;
    }
    o->pos += ahead + side + up;
    Vec3f& pos = o->pos;
    at += pos;
    fn_8021428C(&pos, &at, &lbl_803D6148, out);
    if (o->showText) {
        char buf[100];
        fn_8018E650(buf, "{Pos} %.2f, %.2f, %.2f", pos.x, pos.y, pos.z);
        fn_802D7018(&o->posText, buf);
        fn_802D2A60(&o->posText);
        fn_8018E650(buf, "{Foc} %.2f, %.2f, %.2f", at.x, at.y, at.z);
        fn_802D7018(&o->focusText, buf);
        fn_802D2A60(&o->focusText);
    }
}
