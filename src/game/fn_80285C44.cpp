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
    void SetTranslation(const Vec3f& p)
    {
        float x = p.x, y = p.y, z = p.z;
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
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
struct Bounder { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Update(Inst* i); };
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
struct Def { U16 pad0; U16 flags; char pad4[0xc]; F32 radius; };
struct Src { char pad[0x80]; struct SrcDef { char pad[0x9a]; U16 layer; }; GP(SrcDef) def; };
struct Shadow { char d[0x54]; Shadow() asm("fn_802776E0"); };
struct Ent { char pad[8]; Inst inst; char pad84[0x20 - 2]; U16 layer; char pada4[4]; GP(Shadow) shadow; };
struct Slot {
    U32 id; char pad4[4]; GP(Src) a; F32 fc; Vec3f pos; char pad1c[0xc]; Vec3f vel; char pad34[4]; U16 kind; char pad3a[0x12]; GP(Ent) ent;
};
extern "C" {
Slot* fn_8028435C(void);
int fn_80286FFC(Src*, void*, float, Slot*);
Ent* InstancePool__Alloc(Slot*);
void fn_8028734C(Slot*);
int fn_8029AEA0(Inst*, int, int);
}
extern "C" U32 fn_80285C44(Def* o, Src* a, void* b, float f, Vec3f* v, float t)
{
    Slot* s = fn_8028435C();
    if (!s) return 0;
    if (!fn_80286FFC(a, b, f, s) || !(s->ent = InstancePool__Alloc(s))) {
        fn_8028734C(s);
        return 0;
    }
    s->ent->inst.sphere = (Sphere*)o;
    s->ent->inst.radius = o->radius;
    s->ent->inst.m.SetTranslation(s->pos);
    if (((Def*)(Sphere*)s->ent->inst.sphere)->flags & 0x100) s->ent->layer = a->def->layer;
    else s->ent->layer = 0x11;
    s->ent->shadow = new Shadow;
    s->ent->inst.Bounds();
    fn_8029AEA0(&s->ent->inst, 0, 0);
    s->a = a;
    s->kind = 1;
    s->fc = t;
    s->vel = *v;
    return s->id;
}
