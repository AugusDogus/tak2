#include "port/types.h"
#include "math/vec.h"
struct M4 {
    F32 m[4][4];
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetPos(const Vec3f& p) { m[3][0] = p.x; m[3][1] = p.y; m[3][2] = p.z; }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
struct Inst;
struct Sphere { S32 pad; Vec3f c; F32 r; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Update(Inst* i); };
struct Inst {
    U8 b0, flags; U16 h2; char pad4[0xc]; M4 m; Vec3f center; F32 radius; Vec3f lo; Vec3f hi;
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };
    char pad7c[0x10]; F32 f8c; char pad90[0x70];
    Sphere* Lod(float d)
    {
        if (!(h2 & 4)) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    void Bounds()
    {
        if (flags & 0x20) {
            bounder->Update(this);
        } else {
            Sphere* s = Lod(0.0f);
            if (s) {
                center = m.Transform(s->c);
                lo = Sub(center, radius);
                hi = Add(center, radius);
            }
        }
    }
};
extern "C" {
extern Vec3f lbl_803D6148;
float fn_8020CA60(void);
float fn_8020CAB0(void);
}
// Random upward unit vector used for the texture direction of blob shadows and decals (802F0490, 802EF760).
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f RandUp() {
    Vec3f d;
    Self(d).Set(fn_8020CAB0(), 0.0f, fn_8020CAB0());
    NormFast(Self(d));
    return d;
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; Self(r).Set(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y); return r; }
struct Path {
    char pad[0x14];
    virtual void Q0();
    virtual Vec3f Pos(float t);
    virtual Vec3f Dir(float t);
};
struct Info { char pad[8]; F32 height; };
struct State { char pad[0xb4]; GP(Info) info; F32 t; void SetT(float v) { t = v; } float Height() const { return info->height; } };
struct Blob : Inst { State st; };
struct Obj { char pad[0x34]; Vec3f pos; };
struct Src {
    GP(Obj) obj; char pad4[0x1c]; Vec3f along; Vec3f side; F32 f38; S32 f3c; F32 start; F32 width; F32 len;
    char pad4c[8]; GP(Path) path;
};
extern "C" {
float fn_802F149C(float, float, float, float, Vec3f*, U16*);
void fn_802EEE64(void*, Blob*, int);
void fn_802F12E4(const Vec3f&, const Vec3f&, M4&);
void LeafSystem__InitLeafInstance(State*, int);
}
extern "C" void fn_802EF760(void* A, Src* T, Blob* S)
{
    S->h2 &= 0xfffe;
    Vec3f p;
    if (T->path) {
        float u = (fn_8020CA60() + T->f38) * 0.5f + 0.5f;
        u = u * T->len + T->start;
        S->st.SetT(u);
        p = T->path->Pos(u);
        float w = T->width * fn_8020CAB0();
        Vec3f d = Cross(T->path->Dir(u), lbl_803D6148);
        p += d * w;
        S->f8c = 0.0f;
    } else {
        p = T->obj->pos;
        float u = (fn_8020CA60() + T->f38) * 0.5f + 0.5f;
        p += T->along * (T->len * u);
        float w = u * T->width * 4.0f + T->width;
        p += T->side * (fn_8020CAB0() * w);
    }
    Vec3f n;
    U16 col;
    float h = fn_802F149C(p.x, Self(p).z, 100000.0f, 0.5f, &n, &col);
    Self(p).y = h + S->st.Height();
    fn_802EEE64(A, S, col);
    fn_802F12E4(n, RandUp(), S->m);
    S->m.SetPos(p);
    LeafSystem__InitLeafInstance(&S->st, 1);
    S->Bounds();
}
