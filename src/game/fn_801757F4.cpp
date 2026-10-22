#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_80406F88;           // degrees to radians
extern const F32 lbl_80406F8C;           // radians to degrees
void fn_801B74A0(Vec3f*, Vec3f*, float, float);   // in a1=3 out a2=3   (direction of a heading in degrees)
float fn_8018BDD4(float);                // acos
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
static inline float Fabs(float f)
{
    union { float f; unsigned u; } b;   // a host local: plain type (U32 is the big-endian guest type)
    b.f = f;
    b.u &= 0x7fffffffu;
    return b.f;
}
// Angle (radians) between the ground normal and the horizontal direction of heading `deg`.
static inline float Lean(const Vec3f* n, float deg)
{
    PORT_TEMP(Vec3f, zero)(0.0f, 0.0f, 0.0f);
    PORT_TEMP0(Vec3f, dir);
    fn_801B74A0(&zero, &dir, deg, 1.0f);
    dir.y = 0.0f;
    const volatile Vec3f* d = &dir;      // read back as stored: n.y * 0 must stay a product
    float dot = Mulf(n->x, d->x) + Mulf(n->y, d->y) + Mulf(n->z, d->z);
    if (!OGe(dot, -1.0f))
        dot = -1.0f;
    if (!OLe(dot, 1.0f))
        dot = 1.0f;
    return fn_8018BDD4(dot);
}
// Board ride: tilt the rider to the ground normal n. On the ground (s+0x954) pitch and roll (degrees, s+0x9d0 /
// s+0x9d4) come from the normal's lean along and across the heading; with `smooth` the pitch moves at most 30
// degrees per second. The rider's matrix (pl+0x40) is rebuilt from pitch, yaw (pl+0x36c) and roll.
extern "C" void fn_801757F4(char* s, Vec3f* n, S32 smooth, float unused, float dt)
{
    float pitch;
    float roll;
    if (F(S32, s, 0x954) != 0) {
        float yawDeg = Mulf(F(F32, F(GP(char), s, 0), 0x36c), lbl_80406F8C);
        float a1 = Lean(n, yawDeg);
        pitch = 90.0f - Mulf(a1, lbl_80406F8C);
        float a2 = Lean(n, yawDeg + 90.0f);
        roll = a2 * lbl_80406F8C - 90.0f;
    } else {
        pitch = F(F32, s, 0x9d0);
        roll = F(F32, s, 0x9d4);
    }
    float cur = F(F32, s, 0x9d0);
    float diff = cur - pitch;
    if (smooth != 0 && !OLe(Fabs(diff), Mulf(dt, 30.0f))) {
        float step = OGe(diff, 0.0f) ? Mulf(dt, -30.0f) : Mulf(dt, 30.0f);
        if (!OLe(Fabs(step), Fabs(diff)))
            step = diff;
        F(F32, s, 0x9d0) = cur + step;
    } else {
        F(F32, s, 0x9d0) = pitch;
    }
    char* pl = F(GP(char), s, 0);
    F(F32, s, 0x9d4) = roll;
    float ex = Mulf(F(F32, s, 0x9d0), lbl_80406F88);
    float ey = F(F32, pl, 0x36c);
    float ez = Mulf(roll, lbl_80406F88);
    float six = fn_8018D424(ex), cox = fn_8018D25C(ex);
    float siy = fn_8018D424(ey), coy = fn_8018D25C(ey);
    float siz = fn_8018D424(ez), coz = fn_8018D25C(ez);
    float sxsy = Mulf(six, siy), cxcy = Mulf(cox, coy), sxcy = Mulf(six, coy), cxsy = Mulf(cox, siy);
    F(F32, pl, 0x40) = coy * coz;
    F(F32, pl, 0x44) = siz;
    F(F32, pl, 0x60) = Mulf(-six, siy) * siz + cxcy;
    F(F32, pl, 0x4c) = Mulf(-cox, coy) * siz + sxsy;
    F(F32, pl, 0x58) = sxcy * siz + cxsy;
    F(F32, pl, 0x48) = -siy * coz;
    F(F32, pl, 0x5c) = -six * coz;
    F(F32, pl, 0x50) = cox * coz;
    F(F32, pl, 0x54) = cxsy * siz + sxcy;
}
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbf3f76da;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3f57c732 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=0.016 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x3f154443,a1+0x9d0=0x42200000,a1+0x9d4=0x41447fd2,a2+0=0xbddaad9c,a2+4=0x3f7e6aec,a2+8=0x3cf8d33a
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0x3f56cdf4;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3f31e50c PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0,f2=3.0 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0xbfa0acfd,a1+0x9d0=0x42200000,a1+0x9d4=0xbff79a55,a2+0=0x3e9dac0c,a2+4=0x3f6517c0,a2+8=0x3ea5607d
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbefd5c3c;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbf521b32 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=3.0 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x3eb1d3a5,a1+0x9d0=0x41200000,a1+0x9d4=0x40be336a,a2+0=0x3f1918df,a2+4=0x3f125b39,a2+8=0xbf0fcb98
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbe02cef3;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbf27f683 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=0.016 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0xc001c820,a1+0x9d0=0x41200000,a1+0x9d4=0x41906f7f,a2+0=0xbf1868e3,a2+4=0x3f3958c8,a2+8=0x3eb25e5f
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbf698178;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbf4a2656 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0,f2=0.5 PPC_POKE=a1+0=0x92600000,a1+0x954=0,0x9260036c=0xbfdf0861,a1+0x9d0=0x42200000,a1+0x9d4=0x4179ba46,a2+0=0xbdd35b99,a2+4=0x3f7d6124,a2+8=0xbdc9e325
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbf01a0dd;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3f2f4d56 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0,f2=0.5 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0xbfa17ed0,a1+0x9d0=0xc1a00000,a1+0x9d4=0x3fef3880,a2+0=0xbe5a9bbf,a2+4=0x3f794025,a2+8=0xbda4986a
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbe6346bb;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3e1fdee8 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0,f2=0.5 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x3f930bf2,a1+0x9d0=0x42200000,a1+0x9d4=0x415f87cd,a2+0=0x40800000,a2+4=0x00000000,a2+8=0xc0800000
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbf2b2c66;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbf31f5ca PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=3.0 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x4001cfa8,a1+0x9d0=0x42200000,a1+0x9d4=0xc14c0418,a2+0=0x3e62d1a5,a2+4=0x3f773a24,a2+8=0x3e0a8683
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbf1e33e4;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3f49d224 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=3.0 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x4022cb0f,a1+0x9d0=0x41200000,a1+0x9d4=0x40f3f276,a2+0=0x3eeaa15d,a2+4=0x3f2b7b2e,a2+8=0x3f158ea5
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbf4dbe65;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbebe1ed3 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=0.5 PPC_POKE=a1+0=0x92600000,a1+0x954=0,0x9260036c=0xc01e270b,a1+0x9d0=0xc1a00000,a1+0x9d4=0xc0ea506c,a2+0=0xbe30f46a,a2+4=0x3f7626cd,a2+8=0x3e5aa9be
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0x3f2e191d;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbefde05e PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0,f2=0.016 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x3ffb7646,a1+0x9d0=0xc1a00000,a1+0x9d4=0x40f8a8d5,a2+0=0xbdd7aff8,a2+4=0x3f7bc3f2,a2+8=0x3e16e7e9
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbf4ce88e;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3ea1b361 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=3.0 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x3fe137f4,a1+0x9d0=0xc1a00000,a1+0x9d4=0x416bc89b,a2+0=0x3d890e75,a2+4=0x3f6a476d,a2+8=0x3ecb86fb
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbe9fd80b;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3f41c0a0 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=0.5 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x401c4de8,a1+0x9d0=0x42200000,a1+0x9d4=0x416a1fe3,a2+0=0xbef8b2ba,a2+4=0x3f278965,a2+8=0xbf14570c
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0x3f1b0b7b;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3f1c1f6c PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0,f2=0.5 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0xbf59e373,a1+0x9d0=0x41200000,a1+0x9d4=0xc1358c4b,a2+0=0x40800000,a2+4=0x00000000,a2+8=0xc0800000
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0x3ecc7608;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3ee9bd4e PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=0.016 PPC_POKE=a1+0=0x92600000,a1+0x954=0,0x9260036c=0x3fec1d96,a1+0x9d0=0x42200000,a1+0x9d4=0x406fd080,a2+0=0xbe130f3d,a2+4=0x3f70b274,a2+8=0x3e9e1ac2
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbd39caa2;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3f7771db PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0,f2=0.5 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x3f1d3fa5,a1+0x9d0=0xc1a00000,a1+0x9d4=0xc19ef340,a2+0=0xbe6c7005,a2+4=0x3f63faf3,a2+8=0xbec8ab6e
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbf3319dc;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbf683eca PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=0.5 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x3f151ef0,a1+0x9d0=0x41200000,a1+0x9d4=0x4178ebd3,a2+0=0xbe8864bd,a2+4=0x3f719b90,a2+8=0xbe486fea
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0x3f64f42d;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbe9826fd PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=0.016 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0xbf1bdeef,a1+0x9d0=0x42200000,a1+0x9d4=0x419ccd2e,a2+0=0xbef87cbd,a2+4=0x3f5d4540,a2+8=0xbe06fd4a
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0x3e9c20bd;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbefc364f PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=0.5 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0xbf05be12,a1+0x9d0=0xc1a00000,a1+0x9d4=0x40948eb0,a2+0=0x3ed9613a,a2+4=0x3f674f93,a2+8=0x3d6c21cc
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbd9abf71;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbf466ae9 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=0.016 PPC_POKE=a1+0=0x92600000,a1+0x954=0,0x9260036c=0xbe968e33,a1+0x9d0=0x42200000,a1+0x9d4=0x40890b09,a2+0=0xbd0d1fe6,a2+4=0x3f66a7dc,a2+8=0xbedd6a3f
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0x3f6370c2;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3f7b89a4 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=0.016 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0xbf98451b,a1+0x9d0=0x00000000,a1+0x9d4=0x40bbc327,a2+0=0x40800000,a2+4=0x00000000,a2+8=0xc0800000
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbf47e152;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3e1808c2 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0,f2=3.0 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0xbedaf894,a1+0x9d0=0x42200000,a1+0x9d4=0x416d6c34,a2+0=0x3eb88983,a2+4=0x3f6b1c61,a2+8=0x3e271c94
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0x3eb24300;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0xbb8dd93e PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0,f2=3.0 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0x3f2aae21,a1+0x9d0=0xc1a00000,a1+0x9d4=0xc18ce54a,a2+0=0x3e4f64b7,a2+4=0x3f585a54,a2+8=0xbefd4aba
// ppcdiff-run: PPC_AFTER=fn_801B74A0:a2+0=0xbead96a8;fn_801B74A0:a2+4=0x3e99999a;fn_801B74A0:a2+8=0x3f54e681 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=1,f2=3.0 PPC_POKE=a1+0=0x92600000,a1+0x954=1,0x9260036c=0xc02f3f5f,a1+0x9d0=0x41200000,a1+0x9d4=0x4128108b,a2+0=0xbefb6a45,a2+4=0x3f5ca875,a2+8=0x3e0138bf
