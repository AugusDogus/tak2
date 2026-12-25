// ppcdiff-run: PPC_POKE=a1+0x80=0,a1+0x84=1,a1+0x88=0x40000000,a1+0x8c=0x3f800000,a1+0x90=0   // timed lerp path; --sane trials caught the old fused length (4/200)
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
struct M33 : Mtx33 {
    Vec3f Row(int i) const { return Vec3f(m[i * 3], m[i * 3 + 1], m[i * 3 + 2]); }
    void SetTransposed(const M33& a) {
        m[0] = a.m[0]; m[1] = a.m[3]; m[2] = a.m[6];
        m[3] = a.m[1]; m[4] = a.m[4]; m[5] = a.m[7];
        m[6] = a.m[2]; m[7] = a.m[5]; m[8] = a.m[8];
    }
};
struct M44 {
    F32 m[16];
    void Get(M33& r, Vec3f& p) const {
        r.m[0] = m[0]; r.m[1] = m[1]; r.m[2] = m[2];
        r.m[3] = m[4]; r.m[4] = m[5]; r.m[5] = m[6];
        r.m[6] = m[8]; r.m[7] = m[9]; r.m[8] = m[10];
        p.x = m[12]; p.y = m[13]; p.z = m[14];
    }
};
struct CameraMgr;
struct Camera {
    char p0[0xc];
    VS1(a) virtual void Apply(CameraMgr* m);   // vptr at +0xc
};
struct CameraMgr {
    M44 view;
    Vec3f pos;                        // 0x40
    M33 rot;                          // 0x4c
    S32 stack[4];                     // 0x70
    GP(Camera) cur;                   // 0x80
    S32 blending;                     // 0x84
    F32 blendTime, blendLeft;         // 0x88
    S32 blendOnce;                    // 0x90
    Vec3f fromPos;                    // 0x94
    M33 fromRot;                      // 0xa0
    F32 shake[4];                     // 0xc4
};
struct Clock { F32 dt, f4; F32 pad[4]; };
extern "C" {
extern Clock lbl_803D5278;
extern float lbl_80406F70;            // pi / 2
float fn_8018D424(float);             // sinf
void fn_8021428C(Vec3f* eye, Vec3f* at, Vec3f* up, M44* out);
Vec3f fn_80215160(CameraMgr* o, Vec3f* pos);
}
extern "C" void fn_80214814(CameraMgr* o)
{
    M33 r;
    Vec3f p;
    if (o->cur) o->cur->Apply(o);
    o->view.Get(r, p);
    o->rot.SetTransposed(r);
    o->pos = -p * o->rot;
    if (o->blendLeft > 0.0f && o->blending) {
        o->blendLeft -= lbl_803D5278.dt;
        if (o->blendLeft < 0.0f) {
            o->blendLeft = 0.0f;
            if (o->blendOnce) {
                o->blendOnce = 0;
                o->blending = 0;
            }
        }
        float s = fn_8018D424(lbl_80406F70 * (1.0f - o->blendLeft / o->blendTime));
        Vec3f eye;
        eye = o->pos - o->fromPos;
        eye *= s;
        eye += o->fromPos;
        Vec3f at;
        {
            Vec3f a;
            a = o->fromRot.Row(2);
            a *= -1.0f;
            a += o->fromPos;
            at = o->rot.Row(2);
            at *= -1.0f;
            at += o->pos;
            at -= a;
            at *= s;
            at += a;
        }
        Vec3f up(0.0f, 1.0f, 0.0f);
        {
            Vec3f e;
            e = o->fromRot.Row(1);
            up = o->rot.Row(1);
            up -= e;
            up *= s;
            up += e;
            NormFast(up);
        }
        fn_8021428C(&eye, &at, &up, &o->view);
        o->view.Get(r, p);
        o->rot.SetTransposed(r);
        o->pos = -p * o->rot;
    }
    if (o->shake[0] > 0.0f) {
        o->pos = fn_80215160(o, &o->pos);
        Vec3f fwd, up;
        fwd = o->rot.Row(2);
        up = o->rot.Row(1);
        fwd = o->pos - fwd;
        fn_8021428C(&o->pos, &fwd, &up, &o->view);
    }
}
