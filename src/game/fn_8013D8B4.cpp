#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
static inline unsigned Exp(float f) { return (*(unsigned*)&f >> 23) & 0xff; }
static inline bool Tiny(float a, float b)
{
    unsigned e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Places a viewer frame (matrix c+0x30, position c+0x54) looking at the target (c+4: point pointer at +0x24 raised
// by +8) from the side of `from`: the horizontal direction target -> from (or +z) tilted up 35 degrees is the frame's
// third row, the first row is horizontal and perpendicular, the second their cross product; the position is 5 units
// from the target along the second row.
extern "C" void fn_8013D8B4(char* c, Vec3f* from)
{
    char* t = F(GP(char), c, 4);
    const F32* at = F(GP(F32), t, 0x24);
    float bx = at[0], by = at[1] + F(F32, t, 8), bz = at[2];
    float dx = from->x - bx, dz = from->z - bz;
    volatile float zero = 0.0f;
    float dy = zero;
    float len = fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
    if (!Tiny(len, 1.0f)) {
        float inv = 1.0f / len;
        dx = Mulf(dx, inv);
        dz = Mulf(dz, inv);
    } else {
        dz = 1.0f;
        dx = 0.0f;
    }
    float fx = Mulf(dx, 0.8191519975662231f), fz = Mulf(dz, 0.8191519975662231f), fy = 0.5735759735107422f;
    float sx = fz, sy = zero, sz = -fx;
    volatile float ux = fy * sz - Mulf(sy, fz);
    volatile float uz = fx * sy - Mulf(sx, fy);
    volatile float uy = sx * fz - Mulf(fx, sz);
    float px = bx + Mulf(ux, 5.0f), pz = bz + Mulf(uz, 5.0f), py = by + Mulf(uy, 5.0f);
    F(F32, c, 0x54) = px;
    F(F32, c, 0x5c) = pz;
    F(F32, c, 0x58) = py;
    F(F32, c, 0x30) = sx;
    F(F32, c, 0x34) = sy;
    F(F32, c, 0x38) = sz;
    F(F32, c, 0x3c) = ux;
    F(F32, c, 0x40) = uy;
    F(F32, c, 0x44) = uz;
    F(F32, c, 0x48) = fx;
    F(F32, c, 0x4c) = fy;
    F(F32, c, 0x50) = fz;
}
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
