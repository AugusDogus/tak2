#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=0 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a3=0 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_RANDDATA=1 PPC_ARGS=a3=0 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=1 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=1 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a3=1 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_RANDDATA=1 PPC_ARGS=a3=1 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
#include "game/vtab.h"
#include "math/vec.h"
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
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
        fn_8000FBA0(this, &t);
    }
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
struct Bounder { VS3(a) virtual void Update(Inst* i); };
struct Inst {
    U8 b0, flags; U16 h2; char pad4[0xc]; M4 m; Vec3f center; F32 radius; Vec3f lo; Vec3f hi;
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };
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
struct Range {
    Vec3f lo, hi;
    const Vec3f& Lo() const { return lo; }
    const Vec3f& Hi() const { return hi; }
    Vec3f Half() const { return Vec3f((hi.x - lo.x) * 0.5f, (hi.y - lo.y) * 0.5f, (hi.z - lo.z) * 0.5f); }
};
static inline void Copy(Vec3f& d, const Vec3f& s) { d = s; }
struct Bound {
    S32 type;
    Range box;
    F32 radius;
    void Set(const Range& r)
    {
        Copy(box.lo, r.lo);
        Copy(box.hi, r.hi);
        radius = box.hi.Length();
    }
};
struct BonePart { S32 f0; Bound bound; char p24[0x5c - 0x24]; };
struct PartList { char p0[8]; GP(BonePart) parts; U32 count; const BonePart& At(int i) const { return parts[i]; } };
struct Bone { M4 m; char p40[0xd8 - 0x40]; GP(M4) base; };
struct O {
    char p0[0x34];
    Vec3f pos;          // 0x34
    Mtx33 rot;          // 0x40
    char p64[0x80 - 0x64];
    GP(Inst) inst;      // 0x80
    char p84[0x138 - 0x84];
    Bound bound;        // 0x138
    char p158[0x160 - 0x158];
    GP(PartList) list;  // 0x160
    char p164[0x16c - 0x164];
    S32 f16c;
    char p170[0x270 - 0x170];
    S32 f270;
    char p274[0x27c - 0x274];
    Vec3f world;        // 0x27c
    Vec3f local;        // 0x288
    Vec3f offset;       // 0x294
    void Xf(Vec3f& d, const Vec3f& v) const { d = v * rot + pos; }
};
extern "C" {
void fn_8026F9E0(Range*);
void fn_8026FB34(Range*, Vec3f*, int);
void fn_8026FA30(Range*, const Vec3f*);
Bone* fn_802523B0(O*, int);
Vec3f* fn_802523C0(O*, int);
}
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline float Max3f(float a, float b, float c) { return Max(a, Max(b, c)); }
static inline float Max3(const Vec3f& v) { return Max3f(v.x, v.y, v.z); }
inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Rebuilds the bounds and the centre from the posed bones.
extern "C" void fn_802083D0(O* o, int force, int corners)
{
    PartList* list = o->list;
    if (!list) return;
    if (!o->f16c && !force) return;
    Range box;
    fn_8026F9E0(&box);
    if (corners) {
        for (unsigned i = 0; i < list->count; i++) {
            const BonePart* e = &list->parts[i];
            Vec3f p[8];
            const Bound& bound = e->bound;
            const Range& b = bound.box;
            p[0] = b.Lo();
            p[1] = b.Lo(); p[1].z = b.Hi().z;
            p[2] = b.Lo(); p[2].y = b.Hi().y;
            p[3] = b.Hi(); p[3].x = b.Lo().x;
            p[4] = b.Lo(); p[4].x = b.Hi().x;
            p[5] = b.Hi(); p[5].y = b.Lo().y;
            p[6] = b.Hi(); p[6].z = b.Lo().z;
            p[7] = b.Hi();
            M4 m;
            M4* base = fn_802523B0(o, i)->base;
            m.Mul(*base, fn_802523B0(o, i)->m);
            for (int k = 0; k < 8; k++) p[k] = m.Transform(p[k] + *fn_802523C0(o, i));
            fn_8026FB34(&box, p, 8);
        }
    } else {
        for (unsigned i = 0; i < list->count; i++) {
            float r = list->At(i).bound.radius;
            M4 m;
            M4* base = fn_802523B0(o, i)->base;
            m.Mul(*base, fn_802523B0(o, i)->m);
            Vec3f c = m.Transform(*fn_802523C0(o, i));
            Vec3f e(r, r, r);
            Vec3f lo = c - e;
            Vec3f hi = c + e;
            fn_8026FA30(&box, &lo);
            fn_8026FA30(&box, &hi);
        }
    }
    Vec3f ext = (box.hi - box.lo) * 0.5f;
    o->local = box.lo + ext;
    o->offset = o->local;
    box.lo = Neg(ext);
    box.hi = ext;
    o->bound.Set(box);
    if (o->f270 == 0) o->Xf(o->world, o->local);
    o->inst->radius = Max3(box.hi);
    o->inst->radius *= 2.0f;
    o->inst->Bounds();
}
