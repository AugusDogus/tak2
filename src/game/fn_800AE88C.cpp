// ppcdiff-run: PPC_ARGS=a2=0x20027 PPC_POKE=0x803C5D9C=0x300,0x803C5DA0=0xff00,a4+0=0x355
// ppcdiff-run: PPC_ARGS=a2=0x20027 PPC_POKE=0x803C5D9C=0x300,0x803C5DA0=0xff00,a4+0=0x455
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x40c=0,0x804050A0=3
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x40c=0,0x804050A0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x40c=1,a3+0x18=0x41200000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x4a0=0,a1+0x4a4=0,a1+0x4a8=0,a1+0x4ac=0x41200000,a1+0x4b0=0,a1+0x4b4=0,a3+8=0x40a00000,a3+0xc=0x3f800000,a3+0x10=0,a3+0x18=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x4a0=0,a1+0x4a4=0,a1+0x4a8=0,a1+0x4ac=0x41200000,a1+0x4b0=0,a1+0x4b4=0,a3+8=0xc0a00000,a3+0xc=0x3f800000,a3+0x10=0,a3+0x18=0x41200000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x4a0=0,a1+0x4a4=0,a1+0x4a8=0,a1+0x4ac=0x41200000,a1+0x4b0=0,a1+0x4b4=0,a3+8=0x41a00000,a3+0xc=0x3f800000,a3+0x10=0,a3+0x18=0x41400000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x4a0=0x3f800000,a1+0x4a4=0,a1+0x4a8=0,a1+0x4ac=0x3f800000,a1+0x4b0=0,a1+0x4b4=0,a3+8=0x40000000,a3+0xc=0,a3+0x10=0,a3+0x18=0x40000000
// ppcdiff-run: PPC_ARGS=a2=5
#include "port/types.h"
#include "math/vec.h"
struct TypeId { S32 id, mask; };
struct Obj { S32 type; char p4[0x34 - 4]; Vec3f pos; bool Is(const TypeId& t) const { return (type & t.mask) == t.id; } };
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
struct Sphere { char p0[8]; Vec3f pos; char p14[0x18 - 0x14]; F32 radius; };
struct Seg {
    Vec3f a, b;
    // Point of the segment closest to p.
    Vec3f Closest(const Vec3f& p) const
    {
        Vec3f d = b - a;
        float len = d.Ref().Length();
        if (len == 0.0f) return a;
        Vec3f n = d.Ref() * (1.0f / len);
        Vec3f w = p - a;
        float t = Dot(w, n);
        if (!(t >= 0.0f)) w = a;
        else if (!(t <= len)) w = b;
        else w = a + n * t;
        return w;
    }
    // Squared distance of p from the segment.
    float DistSq(const Vec3f& p) const { return LenSq((p - Closest(p)).Ref()); }
};
struct Trigger { char p0[0x40c]; S32 kind; char p410[0x4a0 - 0x410]; Seg seg; };
extern "C" {
extern TypeId lbl_803C5D9C[];
extern S32 lbl_804050A0;
void fn_800AE4B4(Trigger*, const Vec3f*);
}
// Message handler of the swing trigger: grabbed where an object of the player's class touches it (0x20027), or where
// a sphere reaches its segment (0xb0015); an idle trigger also steps the global 0..3 counter then.
extern "C" void fn_800AE88C(Trigger* s, int msg, void* data, Obj* from)
{
    switch (msg) {
    case 0x20027:
        if (from->Is(lbl_803C5D9C[0])) fn_800AE4B4(s, &from->pos);
        break;
    case 0xb0015: {
        Sphere* m = (Sphere*)data;
        const Seg& g = s->seg;
        if (!(g.DistSq(m->pos) >= m->radius * m->radius)) fn_800AE4B4(s, &m->pos);
        if (s->kind == 0) {
            lbl_804050A0++;
            if (lbl_804050A0 > 3) lbl_804050A0 = 0;
        }
        break;
    }
    }
}
