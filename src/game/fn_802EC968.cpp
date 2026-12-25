#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" M4* fn_802C137C(M4*, const M4*);
struct M4 {
    F32 m[16];
    M4() {}
    void Mul(const M4& a, const M4& b);
    Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); }
    Vec3f Col2() const { return Vec3f(m[2], m[6], m[10]); }
};
inline void M4::Mul(const M4& a, const M4& b)
{
    PORT_TEMP0(M4, r);
    float b0 = b.m[0], b1 = b.m[1], b2 = b.m[2], b3 = b.m[3];
    float b4 = b.m[4], b5 = b.m[5], b6 = b.m[6], b7 = b.m[7];
    float b8 = b.m[8], b9 = b.m[9], b10 = b.m[10], b11 = b.m[11];
    float b12 = b.m[12], b13 = b.m[13], b14 = b.m[14], b15 = b.m[15];
    float x, y, z, w;
    x = a.m[0]; y = a.m[1]; z = a.m[2]; w = a.m[3];
    r.m[0] = x * b0 + y * b4 + z * b8 + w * b12;
    r.m[1] = x * b1 + y * b5 + z * b9 + w * b13;
    r.m[2] = x * b2 + y * b6 + z * b10 + w * b14;
    r.m[3] = x * b3 + y * b7 + z * b11 + w * b15;
    x = a.m[4]; y = a.m[5]; z = a.m[6]; w = a.m[7];
    r.m[4] = x * b0 + y * b4 + z * b8 + w * b12;
    r.m[5] = x * b1 + y * b5 + z * b9 + w * b13;
    r.m[6] = x * b2 + y * b6 + z * b10 + w * b14;
    r.m[7] = x * b3 + y * b7 + z * b11 + w * b15;
    x = a.m[8]; y = a.m[9]; z = a.m[10]; w = a.m[11];
    r.m[8] = x * b0 + y * b4 + z * b8 + w * b12;
    r.m[9] = x * b1 + y * b5 + z * b9 + w * b13;
    r.m[10] = x * b2 + y * b6 + z * b10 + w * b14;
    r.m[11] = x * b3 + y * b7 + z * b11 + w * b15;
    x = a.m[12]; y = a.m[13]; z = a.m[14]; w = a.m[15];
    r.m[12] = x * b0 + y * b4 + z * b8 + w * b12;
    r.m[13] = x * b1 + y * b5 + z * b9 + w * b13;
    r.m[14] = x * b2 + y * b6 + z * b10 + w * b14;
    r.m[15] = x * b3 + y * b7 + z * b11 + w * b15;
    fn_802C137C(this, &r);
}
static inline M4 operator*(const M4& a, const M4& b) { PORT_TEMP0(M4, r); r.Mul(a, b); return r; }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline void Negate(Vec3f& v) { v = -v; }
struct Sprite;
struct Glow { char p0[0x24]; };
struct Halo {
    char p0[0x3c];
    GP(Sprite) sprite;
    char p40[4];
    GP(Halo) next;
};
struct GlowSet {
    char p0[0xc];
    S32 active;
    char p10[4];
    GP(Glow) glows;
    U32 count;
    GP(Sprite) sprites[10];
    GP(Halo) halos;
};
extern "C" {
extern M4 lbl_803E744C;                 // projection
void fn_802ECE70(GlowSet*, const M4*, const Vec3f*, const Vec3f*, U32*, const Vec3f*, Glow*);
int fn_802ED5A4(GlowSet*, const M4*, const Vec3f*, const Vec3f*, const Vec3f*, Halo*);
int EffectHandle__SetFrontPriority(Sprite*);
}

// Per-frame pass over the lens glows and halos of a scene: projects them with view * projection and hides the unused sprites.
extern "C" void fn_802EC968(GlowSet* o, const M4& view)
{
    if (!o->active) return;
    if (!o->count && !o->halos) return;
    PORT_TEMP(M4, vp)(view * lbl_803E744C);
    Vec3f t;
    t = view.Pos();
    PORT_TEMP(Vec3f, cam)(t.x * view.m[0] + t.y * view.m[1] + t.z * view.m[2],
              t.x * view.m[4] + t.y * view.m[5] + t.z * view.m[6],
              t.x * view.m[8] + t.y * view.m[9] + t.z * view.m[10]);
    Negate(cam);
    PORT_TEMP0(Vec3f, fwd);
    fwd = view.Col2();
    Negate(fwd);
    PORT_TEMP(Vec3f, eye)(cam);
    if (o->count) {
        PORT_TEMP0(U32, used);
        used = 0;
        for (U32 i = 0; i < o->count && used < 10; i++) fn_802ECE70(o, &vp, &cam, &fwd, &used, &eye, &o->glows[i]);
        for (U32 j = used; j < 10; j++) EffectHandle__SetFrontPriority(o->sprites[j]);
    }
    for (Halo* h = o->halos; h; h = h->next) {
        if (!fn_802ED5A4(o, &vp, &cam, &fwd, &eye, h)) EffectHandle__SetFrontPriority(h->sprite);
    }
}
