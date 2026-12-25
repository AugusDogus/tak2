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
extern TypeId kClass_Missile[];
extern S32 lbl_804050A0;
void fn_800AE4B4(Trigger*, const Vec3f*);
}
// Message handler of the swing trigger: grabbed where an object of the player's class touches it (0x20027), or where
// a sphere reaches its segment (0xb0015); an idle trigger also steps the global 0..3 counter then.
extern "C" void fn_800AE88C(Trigger* s, int msg, void* data, Obj* from)
{
    switch (msg) {
    case 0x20027:
        if (from->Is(kClass_Missile[0])) fn_800AE4B4(s, &from->pos);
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
