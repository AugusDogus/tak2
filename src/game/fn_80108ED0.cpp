// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x10=0x3f800000,a1+0x14=0,a1+0x18=0,a2+0=0x3f800000,a2+4=0,a2+8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x10=0x3f800000,a1+0x14=0,a1+0x18=0,a2+0=0xbf800000,a2+4=0,a2+8=0,a1+0x3c=0,a1+0x40=0,a1+0x44=0,a1+0x20=0x42c80000
// ppcdiff-run: --sane PPC_POKE=a1+0x10=0x3f800000,a1+0x14=0,a1+0x18=0,a2+0=0xbf800000,a2+4=0,a2+8=0,a1+0x3c=0,a1+0x40=0,a1+0x44=0,a1+0x20=0x3f800000
#include "port/types.h"
#include "math/vec.h"
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float DistSq(const Vec3f& a, const Vec3f& b) { return LenSq(a - b); }
static inline bool Same(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
struct Contact { char p0[8]; F32 radius, dist2; Vec3f p10; S32 hasAxis; F32 f20; Vec3f axis; Vec3f dir; Vec3f pos; };
// Second pass of the contact report: a point p on the far side of the centre from the nearest point; the one closest to
// the mirrored nearest point gives the constraint axis.
extern "C" void fn_80108ED0(Contact* c, Vec3f* p)
{
    if (Same(*p, c->p10)) return;
    Vec3f a, b;
    a = c->p10 - c->pos;
    b = *p - c->pos;
    if (Dot(a, b) > 0.0f) return;
    float d2 = LenSq(a - b);
    c->hasAxis = 1;
    if (d2 >= c->f20) return;
    c->f20 = d2;
    c->axis = *p - c->p10;
}
