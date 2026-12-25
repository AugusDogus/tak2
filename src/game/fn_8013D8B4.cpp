// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3e095b42,0x92610000=0x409a4362,0x92610004=0xbf4fe815,0x92610008=0x408c21c3,a2+0=0xbebddcf2,a2+4=0xbfe117b3,a2+8=0xc0234508
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3f878994,0x92610000=0xbfb38b66,0x92610004=0x3f126f6f,0x92610008=0xc087f47f,a2+0=0x408cc942,a2+4=0xc00fd4bd,a2+8=0x3fff49f8
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3f4fdc64,0x92610000=0x40495b94,0x92610004=0xbf906a6e,0x92610008=0x4086b52c,a2+0=0xbfb2e8d6,a2+4=0xc035dd50,a2+8=0xc095166a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3f96fb3e,0x92610000=0xbf4d77bd,0x92610004=0xbfb805c9,0x92610008=0xc04d5a74,a2+0=0xbf4d77bd,a2+4=0x40425d87,a2+8=0xc04d5a74
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3f23895b,0x92610000=0xc029d7b3,0x92610004=0xbfb3612c,0x92610008=0xc00235d6,a2+0=0xc09af8b3,a2+4=0xc0844e9e,a2+8=0x3f81cc5f
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3ed58866,0x92610000=0x3f85f0c5,0x92610004=0x3f9ba6f6,0x92610008=0xbfb7f503,a2+0=0x40984c91,a2+4=0xbf1ceb9e,a2+8=0xbf218b23
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3f391eb3,0x92610000=0x40563d80,0x92610004=0xbfa51d48,0x92610008=0x400883ce,a2+0=0x409e5d0f,a2+4=0xbfc5b616,a2+8=0x40235041
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3ff8eb03,0x92610000=0xc085fd28,0x92610004=0x3f45c513,0x92610008=0x40831441,a2+0=0xc085fd28,a2+4=0x3fc8319f,a2+8=0x40831441
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3cdf8366,0x92610000=0x3fcac0b2,0x92610004=0xbd6c2e18,0x92610008=0xbfbf1c4c,a2+0=0x3fdc1ea1,a2+4=0xbf0df6b6,a2+8=0xbe3583b5
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3ff332fb,0x92610000=0x408b5afd,0x92610004=0xbece0417,0x92610008=0xc0518e86,a2+0=0xc08d31d6,a2+4=0xc0771ab3,a2+8=0x3fe5b2d9
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3fb02780,0x92610000=0x3ef8ba9e,0x92610004=0x3daf73e9,0x92610008=0x3f88f67e,a2+0=0xc090c1a9,a2+4=0xbffa68e2,a2+8=0xc0445c6d
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+4=0x92600000,0x92600024=0x92610000,0x92600008=0x3f2a89a3,0x92610000=0xc08162e2,0x92610004=0x3dd28c75,0x92610008=0x40106786,a2+0=0xc08162e2,a2+4=0xbf854e9d,a2+8=0x40106786
#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
// Nine elements by rows; the last one by reference: retail loads it after the other stores.
static inline void Set(Mtx33& r, float a, float b, float c, float d, float e, float f, float g, float h, const F32& i)
{
    r.m[0] = a; r.m[1] = b; r.m[2] = c;
    r.m[3] = d; r.m[4] = e; r.m[5] = f;
    r.m[6] = g; r.m[7] = h; r.m[8] = i;
}
struct Target { char p0[8]; F32 height; char pc[0x18]; GP(Vec3f) pos; };
struct Viewer { S32 f0; GP(Target) target; char p8[0x28]; Mtx33 rot; Vec3f pos; };
// Places a viewer frame (matrix c+0x30, position c+0x54) looking at the target (c+4: point pointer at +0x24 raised
// by +8) from the side of `from`: the horizontal direction target -> from (or +z) tilted up 35 degrees is the frame's
// third row, the first row is horizontal and perpendicular, the second their cross product; the position is 5 units
// from the target along the second row.
extern "C" void fn_8013D8B4(Viewer* c, Vec3f* from)
{
    Vec3f at = *c->target->pos;
    AddY(at, c->target->height);
    Vec3f d = *from - at;
    SetY(d, 0.0f);
    if (!Normalize(d)) d.Set(0.0f, 0.0f, 1.0f);
    d *= 0.819152f;
    SetY(d, 0.573576f);
    Vec3f side(d.z, 0.0f, -d.x);
    Vec3f up = Cross(d, side);
    c->pos = at + up * 5.0f;
    Set(c->rot, side.x, side.y, side.z, up.x, up.y, up.z, d.x, d.y, d.z);
}
