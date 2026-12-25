#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x460=0x40a00000,a1+0x464=0x40e00000,a1+0x484=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x460=0x3f800000,a1+0x464=0x41000000,a1+0x484=0xc0000000
#include "math/vec.h"
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct Bounds { S32 kind; Vec3f lo, hi; F32 radius; };
struct Swing { char p0[0x50]; F32 reach; char p54[0x74 - 0x54]; F32 offset; };
struct Trigger { char p0[0x138]; Bounds bounds; char p158[0x410 - 0x158]; Swing swing; };
extern "C" void fn_800AE22C(Trigger* o)
{
    Swing* s = &o->swing;
    Bounds* b = &o->bounds;
    Vec3f& lo = b->lo;
    Vec3f& hi = b->hi;
    float r = Max(s->reach, __builtin_fabsf(s->offset));
    hi.x = r;
    hi.y = r;
    lo = Neg(hi);
    b->radius = hi.Length();
}
