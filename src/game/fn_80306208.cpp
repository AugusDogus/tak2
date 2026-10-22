#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_80406F6C;           // 2 pi
float fn_8018BDD4(float);                // acos
float fn_8018CF54(float);                // sqrt
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Horizontal (xz) distance from the point (x, 0, z) to an arc: centre arc+8, radius arc+0x18, angle range arc+0x1c ..
// arc+0x20 (angle measured from +x toward +z). Inside the range the nearest point is centre + radius * direction;
// outside it the original takes the unit-circle point (sin a, 0, cos a) of the nearer end angle, without centre or
// radius (kept as is).
extern "C" float fn_80306208(void* unused, char* arc, float x, float z)
{
    volatile float zero = 0.0f, one = 1.0f;     // stored reference axes: their zero components still multiply
    float cx = F(F32, arc, 0x8), cy = F(F32, arc, 0xc), cz = F(F32, arc, 0x10);
    float dx = x - cx, dy = zero - cy, dz = z - cz;
    float inv = 1.0f / fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
    float nx = Mulf(dx, inv), ny = Mulf(dy, inv), nz = Mulf(dz, inv);
    float R = F(F32, arc, 0x18);
    float qx = F(F32, arc, 0x8) + Mulf(nx, R), qz = F(F32, arc, 0x10) + Mulf(nz, R);
    float ax0 = zero, ax1 = zero, ax2 = one;    // (0, 0, 1)
    float bx0 = one, bx1 = zero, bx2 = zero;    // (1, 0, 0)
    float c = Mulf(bx0, nx) + Mulf(bx1, ny) + Mulf(bx2, nz);
    if (!OGe(c, -1.0f))
        c = -1.0f;
    if (!OLe(c, 1.0f))
        c = 1.0f;
    float ang = fn_8018BDD4(c);
    float s = Mulf(ax0, nx) + Mulf(ax1, ny) + Mulf(ax2, nz);
    if (!OGe(s, 0.0f))
        ang = lbl_80406F6C - ang;
    float lo = F(F32, arc, 0x1c);
    if (!OGe(ang, lo))
        ang = ang + lbl_80406F6C;
    float hi = F(F32, arc, 0x20);
    if (!OLe(ang, hi)) {
        float dLo = (ang - lo) - lbl_80406F6C, dHi = ang - hi;
        float a = lo;
        if (!OLe(dHi, dLo))
            a = hi;
        float sn = fn_8018D424(a);
        float cs = fn_8018D25C(a);
        qx = sn;
        qz = cs;
    }
    float ex = x - qx, ez = z - qz;
    return fn_8018CF54(ex * ex + Mulf(ez, ez));
}
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-7.308,f2=-4.492 PPC_POKE=a2+0x8=0x3fe143e9,a2+0xc=0x3f000000,a2+0x10=0xbefdf618,a2+0x18=0x4008d031,a2+0x1c=0x3f800000,a2+0x20=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=3.401,f2=8.180 PPC_POKE=a2+0x8=0x3fbfe48d,a2+0xc=0x00000000,a2+0x10=0xc0162e06,a2+0x18=0x3f84201f,a2+0x1c=0x00000000,a2+0x20=0x40400000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-3.945,f2=-7.692 PPC_POKE=a2+0x8=0x3f49c643,a2+0xc=0x3f000000,a2+0x10=0xbf8d80e0,a2+0x18=0x4073ade1,a2+0x1c=0x3f800000,a2+0x20=0x40800000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-8.996,f2=-0.328 PPC_POKE=a2+0x8=0xbfba25bb,a2+0xc=0x3f000000,a2+0x10=0x4011cc89,a2+0x18=0x400bdcef,a2+0x1c=0x40400000,a2+0x20=0x41100000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=2.465,f2=7.219 PPC_POKE=a2+0x8=0x3f97812b,a2+0xc=0x00000000,a2+0x10=0xbea3cade,a2+0x18=0x4047ba0d,a2+0x1c=0x00000000,a2+0x20=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-8.397,f2=-0.790 PPC_POKE=a2+0x8=0x401f2cbc,a2+0xc=0x00000000,a2+0x10=0xbfa50acb,a2+0x18=0x3fb80a34,a2+0x1c=0x3f800000,a2+0x20=0x40e00000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=6.507,f2=4.361 PPC_POKE=a2+0x8=0xc011b570,a2+0xc=0x3f000000,a2+0x10=0xc02946c9,a2+0x18=0x40213a6c,a2+0x1c=0x40400000,a2+0x20=0x41100000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=5.743,f2=1.228 PPC_POKE=a2+0x8=0xbe536baa,a2+0xc=0x00000000,a2+0x10=0x40112773,a2+0x18=0x4076d9fb,a2+0x1c=0x3f800000,a2+0x20=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-1.150,f2=-1.587 PPC_POKE=a2+0x8=0xc024d1cf,a2+0xc=0x00000000,a2+0x10=0xc0393723,a2+0x18=0x3fad02ce,a2+0x1c=0x3f800000,a2+0x20=0x40e00000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=8.294,f2=-6.492 PPC_POKE=a2+0x8=0xbf4f0c70,a2+0xc=0x3f000000,a2+0x10=0xbf302cfc,a2+0x18=0x3fc26a1d,a2+0x1c=0x3f800000,a2+0x20=0x40e00000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-5.639,f2=8.308 PPC_POKE=a2+0x8=0x40177eec,a2+0xc=0x00000000,a2+0x10=0x40043d36,a2+0x18=0x405696d8,a2+0x1c=0x3f800000,a2+0x20=0x40e00000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-7.856,f2=8.415 PPC_POKE=a2+0x8=0xbf0e7f05,a2+0xc=0x00000000,a2+0x10=0xbfbc8d93,a2+0x18=0x4023061e,a2+0x1c=0x40400000,a2+0x20=0x41100000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-7.914,f2=2.942 PPC_POKE=a2+0x8=0x3ded18be,a2+0xc=0x3f000000,a2+0x10=0xbfc58043,a2+0x18=0x3ff17936,a2+0x1c=0x3f800000,a2+0x20=0x40800000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-3.034,f2=-5.638 PPC_POKE=a2+0x8=0x3fbf554e,a2+0xc=0x3f000000,a2+0x10=0xbffd5447,a2+0x18=0x4015a634,a2+0x1c=0x3f800000,a2+0x20=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-6.877,f2=-7.147 PPC_POKE=a2+0x8=0xbf54889a,a2+0xc=0x00000000,a2+0x10=0xbfb51803,a2+0x18=0x403ae54b,a2+0x1c=0x3f800000,a2+0x20=0x40e00000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-8.005,f2=8.309 PPC_POKE=a2+0x8=0xc02eb70d,a2+0xc=0x3f000000,a2+0x10=0xc03cce76,a2+0x18=0x406953f4,a2+0x1c=0x40400000,a2+0x20=0x40800000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-0.078,f2=-2.810 PPC_POKE=a2+0x8=0x3ef14dbc,a2+0xc=0x3f000000,a2+0x10=0xbf5161b2,a2+0x18=0x4015f144,a2+0x1c=0x40400000,a2+0x20=0x40c00000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=4.389,f2=1.864 PPC_POKE=a2+0x8=0x3f6f5331,a2+0xc=0x3f000000,a2+0x10=0xc011f442,a2+0x18=0x406742fd,a2+0x1c=0x3f800000,a2+0x20=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-6.024,f2=-5.208 PPC_POKE=a2+0x8=0x3f07eef0,a2+0xc=0x00000000,a2+0x10=0x3fefe881,a2+0x18=0x4068be3d,a2+0x1c=0x3f800000,a2+0x20=0x40e00000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-8.076,f2=-2.259 PPC_POKE=a2+0x8=0x401c3282,a2+0xc=0x3f000000,a2+0x10=0xc0324ee2,a2+0x18=0x3f86963a,a2+0x1c=0x3f800000,a2+0x20=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-6.904,f2=0.592 PPC_POKE=a2+0x8=0x3eeb5dc1,a2+0xc=0x00000000,a2+0x10=0xc0071c69,a2+0x18=0x40696ebd,a2+0x1c=0x00000000,a2+0x20=0x40400000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=3.726,f2=1.868 PPC_POKE=a2+0x8=0xc030d940,a2+0xc=0x3f000000,a2+0x10=0xbda71a62,a2+0x18=0x403c8866,a2+0x1c=0x40400000,a2+0x20=0x40c00000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=-2.360,f2=-7.508 PPC_POKE=a2+0x8=0xc03f0b23,a2+0xc=0x3f000000,a2+0x10=0x3fa60c6e,a2+0x18=0x3f9af9ea,a2+0x1c=0x00000000,a2+0x20=0x40400000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,f1=8.012,f2=3.744 PPC_POKE=a2+0x8=0xbf80dc33,a2+0xc=0x00000000,a2+0x10=0xc02f0953,a2+0x18=0x4006c19b,a2+0x1c=0x3f800000,a2+0x20=0x40e00000
