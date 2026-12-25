// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a1+0x444=0x41200000,a2+0=0x40a00000,a2+4=0x3f800000,a2+8=0,a1+0x430=0,a1+0x434=0x3f800000,a1+0x438=0
// ppcdiff-run: PPC_POKE=a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a1+0x444=0x41200000,a2+0=0x41a00000,a2+4=0xbf800000,a2+8=0,a1+0x430=0,a1+0x434=0x3f800000,a1+0x438=0
// ppcdiff-run: PPC_POKE=a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a1+0x444=0xc1200000,a2+0=0x40a00000,a2+4=0,a2+8=0
#include "port/types.h"
#include "math/vec.h"
struct Dangle {
    char p0[0x40c];
    F32 along;                 // travelled fraction of the rail
    char p410[8];
    Vec3f start, end, side;
    char p43c[0x444 - 0x43c];
    F32 length;
    char p448[0x768 - 0x448];
    unsigned active : 1, bit30 : 1, wrongSide : 1, rest : 29;
};
extern Vec3f lbl_803C6074;               // offset of the last tested point from the rail
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }
static inline Vec3f Project(const Vec3f& p, const Vec3f& a, const Vec3f& b)
{
    Vec3f d = b - a;
    Vec3f q = a + d.Ref() * (Dot(p - a, d.Ref()) / Dot(d.Ref(), d.Ref())); return q;
}
// Projects a point onto the rail of a moving platform: the travelled fraction (clamped to 0..1), the point's
// offset from the rail in lbl_803C6074, and whether the offset points against the rail's side normal.
extern "C" void fn_800A4A98(Dangle* s, Vec3f* p)
{
    Vec3f q = Project(*p, s->start, s->end);
    s->along = (q - s->start).Length() / s->length;
    s->along = Max(s->along, 0.0f);
    s->along = Min(s->along, 1.0f);
    lbl_803C6074 = *p - q;
    s->wrongSide = Dot(s->side, lbl_803C6074) < 0.0f;
}
