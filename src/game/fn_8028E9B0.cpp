// Spawn one particle of emitter template t and return its handle, or 0. The position is the template's, plus *off and a random
// spread (flattened onto the plane of `up` with 0x20000), culled by the planes and optionally snapped to the ground. Most fields
// are randomised by fn_8029243C(variance, base). `link` / `m` are external force records that replace the kill radius.
#include "port/types.h"
#include "math/vec.h"
struct Particle;
struct M4;
struct Key { F32 value; char pad[0x1c]; U8 kind; char pad2[3]; };
struct Template {
    S32 id;
    U8 fpsLo, fpsHi;
    U8 life, lifeVar;
    S8 dir[3];
    char padb;
    U16 frame0, frame1;
    U16 width, height;
    U8 widthVar, heightVar;
    U8 heightKey;
    U8 collide;
    char pad18[2];
    U16 radius;
    U8 radiusVar;
    char pad1d[3];
    Vec3f pos;
    U16 spread;
    char pad2e[2];
    F32 speed;
    U8 speedVar;
    U8 cone, coneVar;
    char pad37;
    Vec3f spin;
    U8 spinVar;
    char pad45[3];
    F32 f48, f4c, f50;
    U32 flags;
    Key keys[6];
    char pad130[0x148 - 0x130];
    U16 child;
    U8 b14a;
    S8 b14b;
    S16 s14c;
    U8 v14e, v14f, v150;
};
struct Particle {
    U32 id;
    U32 flags;
    S32 type;
    GP(Template) tmpl;
    Vec3f pos;
    Vec3f vel;
    F32 life, invLife;
    F32 f30;
    F32 speed;
    Vec3f rot;
    Vec3f spin;
    F32 f50, f54, f58, f5c;
    S32 f60;
    Vec3f dir;
    F32 radius;                 // or the address of a force record (S32), see SetLink
    Vec3f f74;
    F32 f80;
    F32 f84, f88, f8c, f90;
    F32 f94, f98, f9c, fa0;
    U8 color[4];
    U16 frame;
    U8 faa;
    char padab;
    F32 fac, fb0;
    U32 child;                  // emitter handle, index in the high half
    S32 fb8;
};
struct Emitter {
    U32 id;
    U32 flags;
    char pad8[8];
    GP(M4) mtx;
    F32 own[16];
    char pad54[0xf4 - 0x54];
    GP(Particle) owner;
    char padf8[0x110 - 0xf8];
};
struct Plane { Vec3f n; F32 d; };
struct Planes { S32 n; Plane p[1]; };
struct Seg { Vec3f a, b; };
struct Hit { Vec3f pos; };
extern "C" {
extern const F32 lbl_80406F6C;        // 2 pi
extern F32 lbl_80406F70;        // degrees to radians
extern Vec3f lbl_803D5774;      // static forward axis (1, 0, 0)
extern S32 lbl_8040601C;        // its guard
extern M4 lbl_803D5FF8;         // camera matrix
extern Vec3f lbl_803D6148;      // world up
extern GP(Emitter) gParticleEmitters[];
extern S32 gSplashes, gWater;
extern S32 lbl_80406058;        // random state
float fn_8029243C(float base, int var);
int fn_80292544(int a, int b);
int Particle__UpdateColor(Particle* p, float f);
Particle* Particle__AllocEntry(int type);
int Rand__RangeInt(S32* st, int lo, int hi);
float fn_801CDF9C(S32* st, float range);
float sinf(float);       // sinf
float cosf(float);       // cosf
M4* Mtx44_Copy(M4*, const M4*);   // in a2=16  (out-of-line copy of operator=)
int fn_802FC184(int world, Seg* s, Hit* h, int a);   // in a2=6 out a3=3
int fn_802DD678(int world, Seg* s, Hit* h, int a);   // in a2=6 out a3=3
void* memset(void*, int, unsigned long);
unsigned fn_80293114(int type, int id, Vec3f* pos, Vec3f* vel, Vec3f* dir, int on, Vec3f* up, int a, int b, int bit);   // in a3=3
}
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotX(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        Mtx44_Copy(this, &t);
    }
    void SetRotY(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = roty(a) * *this
    void PreRotY(float a)
    {
        PORT_TEMP0(M4, ts);
        M4& s = ts;
        s.SetRotY(a);
        Mul(s, *this);
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
    Vec3f Rotate(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2]);
    }
    void SetAxes(const Vec3f& x, const Vec3f& y, const Vec3f& z)
    {
        m[0][0] = x.x; m[0][1] = x.y; m[0][2] = x.z;
        m[1][0] = y.x; m[1][1] = y.y; m[1][2] = y.z;
        m[2][0] = z.x; m[2][1] = z.y; m[2][2] = z.z;
    }
};

static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline void SetRows(Mtx33& m, const Vec3f& x, const Vec3f& y, const Vec3f& z)
{
    m.m[0] = x.x; m.m[1] = x.y; m.m[2] = x.z;
    m.m[3] = y.x; m.m[4] = y.y; m.m[5] = y.z;
    m.m[6] = z.x; m.m[7] = z.y; m.m[8] = z.z;
}
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline U8 Color(float v, float s) { float c = v * 255.0f; return (U8)(int)(s * c); }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline float LenSqXZ(const Vec3f& v) { return v.x * v.x + v.z * v.z; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline Vec3f RotateTo(Vec3f& d, const Vec3f& v, const M4& A)
{
    d.Set(v.x * A.m[0][0] + v.y * A.m[1][0] + v.z * A.m[2][0],
          v.x * A.m[0][1] + v.y * A.m[1][1] + v.z * A.m[2][1],
          v.x * A.m[0][2] + v.y * A.m[1][2] + v.z * A.m[2][2]);
    return d;
}
static inline void SetLink(Particle* p, int v) { PORT_F(S32, &p->radius, 0) = v; }
static inline void SetX(Vec3f& v, float x) { v.x = x; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }

extern "C" unsigned fn_8028E9B0(int type, Vec3f* off, Vec3f* up, F32* speedp, Vec3f* addv, unsigned flags, float f1, float f2, float f3,
                                float f4, float f5, Template* t, int bit, M4* mtx, int j, Planes* planes, int link, int m)
{
    Vec3f pos = t->pos;
    if (off) pos += *off;
    if (t->spread) {
        float s = (float)t->spread * (10.0f / 65535.0f);
        Vec3f d;
        d.x = fn_8029243C(s, 255);
        d.z = fn_8029243C(s, 255);
        if (t->flags & 0x20000) {
            SetY(d, 0.0f);
            if (up && up->y < 0.99f && up->y > -0.99f) {
                Vec3f a, b;
                a = Vec3f(0.0f, 1.0f, 0.0f) - *up * up->y;
                Norm(a);
                b = Cross(a, *up);
                Mtx33 r;
                SetRows(r, a, *up, b);
                d = d * r;
            }
        } else {
            d.y = fn_8029243C(s, 255);
        }
        pos += d;
    }
    if (planes) {
        for (int i = 0; i < planes->n; i++) {
            const Plane& p = planes->p[i];
            if ((pos * p.n).Ref().Sum() + p.d > 0.0f) return 0;
        }
    }
    if (t->collide & 0x10) {
        PORT_TEMP0(Seg, s);
        PORT_TEMP0(Hit, h);
        s.a = pos;
        s.a.y -= 1.0f;
        s.b = pos;
        s.b.y += 1.0f;
        if (fn_802FC184(gSplashes, &s, &h, 0) != -1) {
            SetY(pos, h.pos.y);
        } else {
            PORT_TEMP0(Hit, h2);
            if (!fn_802DD678(gWater, &s, &h2, 0)) return 0;
            SetY(pos, h2.pos.y);
        }
    }
    Particle* p = Particle__AllocEntry(type);
    if (!p) return 0;
    p->type = type;
    p->flags = flags | 0x80000;
    if (bit != -1) p->flags |= 0x1000 << bit;
    p->tmpl = t;
    p->fb8 = 0;
    p->frame = t->frame0;
    p->faa = 1;
    p->flags |= 0x200;
    if (t->frame0 == t->frame1) {
        p->flags &= ~0x200;
    } else if (t->flags & 0x80) {
        p->frame = Rand__RangeInt(&lbl_80406058, t->frame0, t->frame1);
    }
    if (t->fpsLo == 0) {
        p->flags &= ~0x200;
    } else {
        p->fac = p->fb0 = 1.0f / (float)fn_80292544(t->fpsLo, t->fpsHi);
    }
    p->f30 = f5;
    p->life = (float)t->life * (30.0f / 255.0f);
    p->life = fn_8029243C(p->life, t->lifeVar);
    p->invLife = 1.0f / p->life;
    p->radius = (float)t->radius * (500.0f / 65535.0f);
    p->radius = fn_8029243C(p->radius, t->radiusVar);
    p->radius *= p->radius;
    if (p->radius != 0.0f) {
        p->flags |= 0x40000;
        p->flags &= ~0x20000;
        p->flags &= ~0x1000000;
    }
    if (link) {
        SetLink(p, link);
        p->f80 = 0.0f;
        p->flags |= 0x10000;
        p->flags |= 0x1000000;
        p->flags &= ~0x20000;
        p->flags &= ~0x40000;
        Vec3f& o = p->f74;
        Zero(o);
        if (t->spread) {
            float s = (float)t->spread * (10.0f / 65535.0f);
            o.x = fn_8029243C(s, 255);
            o.z = fn_8029243C(s, 255);
            if (!(t->flags & 0x20000)) o.y = fn_8029243C(s, 255);
        }
    }
    if (p->flags & 0x20000) {
        SetLink(p, m);
        p->flags &= ~0x40000;
        p->flags &= ~0x1000000;
    }
    p->f50 = f1;
    p->f5c = f4;
    p->flags |= 0x78;
    Key* k = p->tmpl->keys;
    if (t->flags & 0x4000000) {
        if (k[2].kind == 3 || p->life == 0.0f) {
            p->color[0] = Color(k[2].value, f4);
            p->flags &= ~8;
        }
        if (k[3].kind == 3 || p->life == 0.0f) {
            p->color[1] = Color(k[3].value, f4);
            p->flags &= ~0x10;
        }
        if (k[4].kind == 3 || p->life == 0.0f) {
            p->color[2] = Color(k[4].value, f4);
            p->flags &= ~0x20;
        }
    } else {
        p->flags &= ~0x30;
        if (k[2].kind == 3 || p->life == 0.0f) {
            Particle__UpdateColor(p, k[2].value);
            p->flags &= ~8;
        }
    }
    p->f58 = f3;
    if (k[5].kind == 3 || p->life == 0.0f) {
        p->color[3] = Color(k[5].value, f3);
        p->flags &= ~0x40;
    }
    p->f54 = f2;
    p->flags |= 0x80;
    p->flags |= 0x100;
    p->f9c = fn_8029243C((float)t->width * (100.0f / 65535.0f), t->widthVar) * f2 * 0.5f;
    if (k[0].kind == 3 || p->life == 0.0f) {
        p->f94 = p->f9c * k[0].value;
        p->flags &= ~0x80;
    }
    if (t->flags & 0x20) {
        p->fa0 = p->f9c;
        p->f98 = p->f94;
        if (!(p->flags & 0x80)) p->flags &= ~0x100;
    } else {
        p->fa0 = fn_8029243C((float)t->height * (100.0f / 65535.0f), t->heightVar) * f2 * 0.5f;
        if (k[t->heightKey].kind == 3 || p->life == 0.0f) {
            p->f98 = p->fa0 * k[t->heightKey].value;
            p->flags &= ~0x100;
        }
    }
    p->pos = pos;
    if (p->flags & 0x60000) p->f74 = pos;

    Vec3f v;
    if (up) v = *up;
    else v.Set((float)t->dir[0] * (1.0f / 127.0f), (float)t->dir[1] * (1.0f / 127.0f), (float)t->dir[2] * (1.0f / 127.0f));
    float speed;
    if (speedp) speed = *speedp;
    else speed = t->speed;
    speed = fn_8029243C(speed, t->speedVar);
    if (t->cone || t->coneVar) {
        if (!lbl_8040601C) {
            lbl_803D5774.x = 1.0f;
            lbl_803D5774.y = 0.0f;
            lbl_803D5774.z = 0.0f;
            lbl_8040601C = 1;
        }
        PORT_TEMP0(M4, M);
        PORT_TEMP0(M4, B);
        Vec3f y, z;
        float a = fn_801CDF9C(&lbl_80406058, lbl_80406F6C);
        M.SetRotX(a);
        float unit = lbl_80406F70 * (1.0f / 255.0f);
        a = (float)t->cone * unit;
        if (t->coneVar) a += fn_801CDF9C(&lbl_80406058, (float)t->coneVar * unit);
        {
            PORT_TEMP0(M4, tr);
            M4& r = tr;
            r.SetRotY(a);
            M.Mul(r, M);
        }
        B.SetIdentity();
        if (v.x != 1.0f) {
            y = Vec3f(1.0f, 0.0f, 0.0f) - v * v.x;
            y.Normalize();
            z = Cross(v, y);
            B.SetAxes(v, y, z);
        }
        v = M.Transform(lbl_803D5774);
        v = B.Transform(v);
    }
    if (mtx) RotateTo(v, v, *mtx);
    p->vel = v * speed;
    p->speed = speed;
    p->f60 = j;
    if (addv) p->vel += *addv;
    if (t->flags & 4) {
        RotateTo(p->vel, p->vel, lbl_803D5FF8);
        p->pos = lbl_803D5FF8.Transform(p->pos);
    }
    if (t->flags & 0x40) {
        p->rot.Set(fn_8029243C(lbl_80406F6C, 100), fn_8029243C(lbl_80406F6C, 100), fn_8029243C(lbl_80406F6C, 100));
        if (X(p->rot) < -lbl_80406F6C * 0.75f) {
            while (X(p->rot) < -lbl_80406F6C * 0.75f) SetX(p->rot, X(p->rot) + lbl_80406F6C);
        } else {
            while (X(p->rot) > lbl_80406F6C * 0.25f) SetX(p->rot, X(p->rot) - lbl_80406F6C);
        }
        if (Y(p->rot) < -lbl_80406F6C * 0.75f) {
            while (Y(p->rot) < -lbl_80406F6C * 0.75f) SetY(p->rot, Y(p->rot) + lbl_80406F6C);
        } else {
            while (Y(p->rot) > lbl_80406F6C * 0.25f) SetY(p->rot, Y(p->rot) - lbl_80406F6C);
        }
        if (Z(p->rot) < -lbl_80406F6C * 0.75f) {
            while (Z(p->rot) < -lbl_80406F6C * 0.75f) SetZ(p->rot, Z(p->rot) + lbl_80406F6C);
        } else {
            while (Z(p->rot) > lbl_80406F6C * 0.25f) SetZ(p->rot, Z(p->rot) - lbl_80406F6C);
        }
    } else {
        memset(&p->rot, 0, sizeof(p->rot));
    }
    Vec3f& spin = p->spin;
    const Vec3f& base = t->spin;
    if (t->spinVar == 0) {
        spin = base;
    } else {
        spin.Set(fn_8029243C(base.x, t->spinVar), fn_8029243C(base.y, t->spinVar), fn_8029243C(base.z, t->spinVar));
    }
    if (p->spin.x != 0.0f || spin.y != 0.0f || spin.z != 0.0f || p->tmpl->f50 > 0.0f) p->flags |= 2;
    if (t->flags & 1) {
        p->dir = p->vel;
        p->dir.Normalize();
        p->flags |= 0x100000;
    }
    if (t->flags & 0x200) p->flags |= 4;
    if ((t->flags & 0xc00200) == 0x800200 && t->f48 == 0.0f) p->flags |= 0x400000;
    if (t->b14a || t->b14b) {
        p->f84 = (float)t->b14a * (10.0f / 255.0f);
        p->f84 = fn_8029243C(p->f84, t->v14e);
        p->f88 = (float)t->b14b * (5.0f / 127.0f);
        p->f88 = fn_8029243C(p->f88, t->v14f);
        p->f8c = 0.0f;
        if (t->flags & 0x100000) p->f8c = fn_8029243C(lbl_80406F6C, 100);
        p->f90 = (float)t->s14c * (200.0f / 32767.0f);
        p->f90 = fn_8029243C(p->f90, t->v150);
    } else {
        p->f84 = 0.0f;
        p->f88 = 0.0f;
        p->f8c = 0.0f;
        p->f90 = 0.0f;
    }
    if (t->collide & 0x10) {
        p->flags |= 0x10000;
        Zero(p->vel);
        p->dir = lbl_803D6148;
        p->flags |= 0x100000;
    }
    if ((t->collide & 4) && t->f48 >= 0.0f) {
        if (LenSqXZ(p->vel) == 0.0f || t->f4c < 0.0f) {
            PORT_TEMP0(Seg, s);
            PORT_TEMP0(Hit, h);
            s.a = p->pos;
            s.b = p->pos;
            s.b.y += 10.0f;
            int got = 0;
            if (fn_802FC184(gSplashes, &s, &h, 0) != -1) {
                got = 1;
            } else {
                PORT_TEMP0(Hit, h2);
                if (fn_802DD678(gWater, &s, &h2, 0)) {
                    h.pos = h2.pos;
                    got = 1;
                }
            }
            if (got) {
                float d = Y(h.pos) - Y(p->pos);
                d *= d;
                if (p->flags & 0x40000) {
                    p->radius = Min(p->radius, d);
                } else {
                    p->radius = d;
                    p->flags |= 0x40000;
                }
                p->flags |= 0x800000;
            }
        }
    }
    p->child = 0;
    if (t->child != 0xffff) {
        Vec3f* vel = 0;
        int still = 1;
        if (!(p->flags & 0x10000)) {
            vel = &p->vel;
            still = 0;
        }
        Vec3f* dir = 0;
        int on = 0;
        if (!(t->flags & 0x20000000)) {
            dir = &p->vel;
            on = 1;
            if (LenSq(*dir) == 0.0f) {
                dir = 0;
                on = 0;
            }
        }
        if ((p->child = fn_80293114(p->type, t->child, &p->pos, vel, dir, on, &lbl_803D6148, still, 0, bit))) {
            Emitter* e = &gParticleEmitters[0][PORT_F(U16, &p->child, 0)];
            e->owner = p;
            e->flags &= ~0x40;
            if (p->flags & 0x2000000) e->flags |= 0x100000;
            if (p->f84 != 0.0f || p->f88 != 0.0f) {
                e->flags |= 0x10000;
                e->mtx = (M4*)e->own;
            }
        }
    }
    return p->id;
}
