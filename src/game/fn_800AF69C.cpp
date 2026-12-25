// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x90=0,a1+0x94=0,a1+0x98=0,a1+0x9c=0x41200000,a1+0xa0=0,a1+0xa4=0,a1+0xa8=0x41200000,a2+0=0x40a00000,a2+4=0x3f800000,a2+8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x90=0,a1+0x94=0,a1+0x98=0,a1+0x9c=0x41200000,a1+0xa0=0,a1+0xa4=0,a1+0xa8=0x41200000,a2+0=0x41f00000,a2+4=0x3f800000,a2+8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x90=0,a1+0x94=0,a1+0x98=0,a1+0x9c=0x41200000,a1+0xa0=0,a1+0xa4=0,a1+0xa8=0xc1200000,a2+0=0x40a00000,a2+4=0x3f800000,a2+8=0
#include "port/types.h"
#include "math/vec.h"
// Hanging bone chain (rope) embedded at +0x410 of the swing trigger; fn_800AEC94 .. fn_800AFFF4 are its members.
struct Chain {
    char p0[8];
    S32 count;               // +0x08 joints
    char pc[0x38 - 0xc];
    F32 stiffness;           // +0x38
    F32 f3c, f40;
    F32 sag;                 // +0x44
    char p48[0x5c - 0x48];
    F32 load;                // +0x5c position of the load, 0..1
    F32 weight;              // +0x60
    char p64[0x6c - 0x64];
    Vec3f vel;               // +0x6c
    char p78[0x90 - 0x78];
    Vec3f a, b;              // +0x90, +0x9c ends
    F32 len;                 // +0xa8
    F32 yaw;                 // +0xac
    char pb0[0xb8 - 0xb0];
    U32 flags;               // +0xb8: 0x80000000 loaded, 0x40000000, 0x20000000
};
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Closest(const Vec3f& a, const Vec3f& b, const Vec3f& p)
{
    Vec3f d = b - a;
    Vec3f r = a + d.Ref() * (Dot(p - a, d.Ref()) / Dot(d.Ref(), d.Ref()));
    return r;
}
// Put a load of weight w on a bone chain (o) at the point p: p is projected on the chain's axis; the distance of the
// projection from the start, divided by the chain length and clamped to 0..1, is the load position; the sag strength
// follows from the weight and the stiffness.
extern "C" void fn_800AF69C(Chain* o, Vec3f* p, float w)
{
    Vec3f c = Closest(o->a, o->b, *p);
    o->load = (c - o->a).Length() / o->len;
    o->load = Max(o->load, 0.0f);
    o->load = Min(o->load, 1.0f);
    o->flags |= 0x80000000;
    o->weight = w;
    o->sag = w * 9.8f / (o->stiffness * 0.8333333f);
}
