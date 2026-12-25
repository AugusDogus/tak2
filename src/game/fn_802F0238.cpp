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
    bool Dyn() const { return flags & 0x20; }
    bool HasLods() const { return (h2 & 4) != 0; }
    Sphere* Lod(float d)
    {
        if (!HasLods()) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    void Bounds()
    {
        if (Dyn()) bounder->Update(this);
        else { Sphere* s = Lod(0.0f); if (s) { center = m.Transform(s->c); lo = Sub(center, radius); hi = Add(center, radius); } }
    }
};
struct Info { char pad[8]; F32 height; };
struct State { float H() const { return info->height; } char pad[0xb4]; GP(Info) info; F32 t; F32 bc; };
struct Blob : Inst { State st; };
struct Patch { Vec3f pos; F32 fc; F32 rad; char pad14[8]; S32 on; GP(Blob) blobs; S32 count; Blob* Arr() { return blobs; } };
extern "C" {
void fn_802F0490(Vec3f* c, float rad, float h, M4* o, U16* col);
void fn_802EEE64(void*, Blob*, int);
void LeafSystem__InitLeafInstance(State*, int);
}
extern "C" void fn_802F0238(void* o, Patch* s)
{
    for (int i = 0; i < s->count; i++) {
        U16 col;
        fn_802F0490(&s->pos, s->rad, s->Arr()[i].st.H(), &s->blobs[i].m, &col);
        LeafSystem__InitLeafInstance(&s->blobs[i].st, 1);
        fn_802EEE64(o, &s->blobs[i], col);
        s->blobs[i].Bounds();
    }
}
