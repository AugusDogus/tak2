#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_80406F88;           // degrees to radians
extern const F32 lbl_80406F8C;           // radians to degrees
void fn_801B74A0(Vec3f*, Vec3f*, float, float);   // in a1=3 out a2=3   (direction of a heading in degrees)
float fn_8018BDD4(float);                // acos
float fn_8018CF54(float);                // sqrt
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Unit horizontal direction of heading `deg` dotted with n.
static inline float Along(const Vec3f* n, float deg)
{
    PORT_TEMP(Vec3f, zero)(0.0f, 0.0f, 0.0f);
    PORT_TEMP0(Vec3f, dir);
    fn_801B74A0(&zero, &dir, deg, 1.0f);
    dir.y = 0.0f;
    const volatile Vec3f* d = &dir;      // read back as stored (0 * infinity must stay a product)
    float x = d->x, y = d->y, z = d->z;
    float inv = 1.0f / fn_8018CF54(Mulf(x, x) + Mulf(y, y) + Mulf(z, z));
    return Mulf(Mulf(x, inv), n->x) + Mulf(Mulf(y, inv), n->y) + Mulf(Mulf(z, inv), n->z);
}
// Slope angle in degrees (0 = level) from the normal's component along one horizontal axis.
static inline float Slope(float dot)
{
    float c = dot;
    if (!OGe(c, -1.0f))
        c = -1.0f;
    if (!OLe(c, 1.0f))
        c = 1.0f;
    float a = Mulf(fn_8018BDD4(c), lbl_80406F8C);
    if (!OLe(a, 90.0f))
        a = 180.0f - a;
    return 90.0f - a;
}
// Board ride: slope of the ground (normal n) under a board heading `yaw`: s+0x9f4 = tilt across the heading (signed,
// bit 1 of s+0x998 when negative), s+0x9f8 = tilt along it (bit 2).
extern "C" void fn_80175EEC(char* s, Vec3f* n, float yaw)
{
    float deg = Mulf(yaw, lbl_80406F8C);
    float dSide = Along(n, deg + 90.0f);
    float dFwd = Along(n, deg);
    float side = Slope(dSide);
    float fwd = Slope(dFwd);
    if (!OGe(dSide, 0.0f)) {
        side = -side;
        F(U32, s, 0x998) = F(U32, s, 0x998) | 1;
    } else {
        F(U32, s, 0x998) = F(U32, s, 0x998) & ~1u;
    }
    if (!OGe(dFwd, 0.0f)) {
        fwd = -fwd;
        F(U32, s, 0x998) = F(U32, s, 0x998) | 2;
    } else {
        F(U32, s, 0x998) = F(U32, s, 0x998) & ~2u;
    }
    F(F32, s, 0x9f8) = fwd;
    F(F32, s, 0x9f4) = side;
}
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=0.5 PPC_POKE=a1+0x998=0,a2+0=0xbed22bd3,a2+4=0x3f5d533b,a2+8=0xbe946f44
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=0.5 PPC_POKE=a1+0x998=3,a2+0=0xbda34478,a2+4=0x3f793313,a2+8=0x3e5bc90b
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=-2.0 PPC_POKE=a1+0x998=16,a2+0=0xbf456c61,a2+4=0x3f0643ba,a2+8=0x3eb8bfbd
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=3.0 PPC_POKE=a1+0x998=0,a2+0=0xbe2949b0,a2+4=0x3f718798,a2+8=0xbe9314f9
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=-2.0 PPC_POKE=a1+0x998=3,a2+0=0xbe9b9664,a2+4=0x3f6588c3,a2+8=0x3ea4e6f0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=0.5 PPC_POKE=a1+0x998=16,a2+0=0x40400000,a2+4=0x00000000,a2+8=0xc0400000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=0.5 PPC_POKE=a1+0x998=16,a2+0=0x3e7f9993,a2+4=0x3f7796c2,a2+8=0xbd459a75
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=3.0 PPC_POKE=a1+0x998=16,a2+0=0x3de03b08,a2+4=0x3f6b8a7e,a2+8=0xbec091ff
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=-2.0 PPC_POKE=a1+0x998=16,a2+0=0xbea6d856,a2+4=0x3f6e31e6,a2+8=0xbe2b931c
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=3.0 PPC_POKE=a1+0x998=0,a2+0=0xbe2cd7bb,a2+4=0x3f6e7538,a2+8=0x3ea50150
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=3.0 PPC_POKE=a1+0x998=3,a2+0=0x3e1fbb8c,a2+4=0x3f7ac75b,a2+8=0x3e01b2ff
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=3.0 PPC_POKE=a1+0x998=3,a2+0=0x40400000,a2+4=0x00000000,a2+8=0xc0400000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=0.5 PPC_POKE=a1+0x998=16,a2+0=0xbe1dc46c,a2+4=0x3f734032,a2+8=0xbe8ab329
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=-2.0 PPC_POKE=a1+0x998=0,a2+0=0xbf05536f,a2+4=0x3f55bf90,a2+8=0x3e361238
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=3.0 PPC_POKE=a1+0x998=3,a2+0=0x3f25135a,a2+4=0x3f3bd438,a2+8=0xbe5b51d8
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=3.0 PPC_POKE=a1+0x998=3,a2+0=0xbee43a3b,a2+4=0x3f6038af,a2+8=0x3e3d43a8
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=-2.0 PPC_POKE=a1+0x998=3,a2+0=0x3ef52ffe,a2+4=0x3f6076ac,a2+8=0x3d315d57
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=0.5 PPC_POKE=a1+0x998=0,a2+0=0x40400000,a2+4=0x00000000,a2+8=0xc0400000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=3.0 PPC_POKE=a1+0x998=0,a2+0=0x3e3ec557,a2+4=0x3f799000,a2+8=0x3dfa6f6c
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x92600000,f1=0.5 PPC_POKE=a1+0x998=16,a2+0=0x3f5c3d56,a2+4=0x3edbeb2f,a2+8=0xbe8c900d
