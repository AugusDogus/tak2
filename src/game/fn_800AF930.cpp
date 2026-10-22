#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Length of the projection of d on the axis a (the axis is read back from memory as the original does, so zero
// components still multiply).
static inline float ProjLen(const volatile F32* a, float dx, float dy, float dz)
{
    float ax = a[0], ay = a[1], az = a[2];
    float t = Mulf(ax, dx) + Mulf(ay, dy) + Mulf(az, dz);
    float n = Mulf(ax, ax) + Mulf(ay, ay) + Mulf(az, az);
    float inv = 1.0f / n;
    float px = Mulf(Mulf(ax, t), inv), py = Mulf(Mulf(ay, t), inv), pz = Mulf(Mulf(az, t), inv);
    return fn_8018CF54(Mulf(px, px) + Mulf(py, py) + Mulf(pz, pz));
}
// Sets an idle mover's 2-D speed split (p+0x64 sideways, p+0x68 vertical; only while p+0x60 is 0): the offset from
// `pt` to its goal (p+0x90) is measured along its own sideways axis (x axis turned by the yaw p+0xac) and along y, and
// the pair is scaled to length p+0x38 (all vertical when the offset is zero).
extern "C" void fn_800AF930(char* p, Vec3f* pt)
{
    if (!(F(F32, p, 0x60) == 0.0f))
        return;
    float dx = F(F32, p, 0x90) - pt->x, dy = F(F32, p, 0x94) - pt->y, dz = F(F32, p, 0x98) - pt->z;
    float ang = F(F32, p, 0xac);
    F32 unit[3];
    unit[0] = 1.0f; unit[1] = 0.0f; unit[2] = 0.0f;
    const volatile F32* u = unit;
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    float uz = u[2], ux = u[0], uy = u[1];
    F32 side[3];
    side[0] = ux * c + Mulf(uz, s);
    side[1] = uy;
    side[2] = ux * -s + Mulf(uz, c);
    F32 up[3];
    up[0] = 0.0f; up[1] = 1.0f; up[2] = 0.0f;
    float l1 = ProjLen(side, dx, dy, dz);
    float l2 = ProjLen(up, dx, dy, dz);
    F(F32, p, 0x64) = l1;
    F(F32, p, 0x68) = l2;
    float tot = F(F32, p, 0x64) * F(F32, p, 0x64) + Mulf(l2, l2);
    if (tot == 0.0f) {
        F(F32, p, 0x64) = 0.0f;
        F(F32, p, 0x68) = F(F32, p, 0x38);
        return;
    }
    float inv = 1.0f / fn_8018CF54(tot);
    F(F32, p, 0x64) = F(F32, p, 0x64) * inv;
    F(F32, p, 0x68) = F(F32, p, 0x68) * inv;
    float k = F(F32, p, 0x38);
    F(F32, p, 0x64) = F(F32, p, 0x64) * k;
    F(F32, p, 0x68) = F(F32, p, 0x68) * k;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0x3f112b2e,a1+0x38=0x3faf2341,a1+0x90=0xc09985e3,a2+0=0xc099636f,a1+0x94=0xbe064e6f,a2+4=0xc05043ad,a1+0x98=0x4061ba6f,a2+8=0xbf65d73a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0x4023c02c,a1+0x38=0x40290f88,a1+0x90=0xc00b41b1,a2+0=0x3ed07e71,a1+0x94=0xc0005f71,a2+4=0xc0145770,a1+0x98=0x402b59c3,a2+8=0x4034ee05
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0xc002e5f5,a1+0x38=0x40025534,a1+0x90=0xbfb6c429,a2+0=0x3fbbd30e,a1+0x94=0xc03671b6,a2+4=0xc0668127,a1+0x98=0x3f469184,a2+8=0xbdfb558c
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0x3e811347,a1+0x38=0x4036aa92,a1+0x90=0x4076a135,a2+0=0xbee4226c,a1+0x94=0x40353c1e,a2+4=0x3e891058,a1+0x98=0x3fc4ac28,a2+8=0xc0537387
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0xc0241123,a1+0x38=0x406e7269,a1+0x90=0x4010bfe8,a2+0=0x4010bfe8,a1+0x94=0x3d4568f9,a2+4=0x3d4568f9,a1+0x98=0x4099a957,a2+8=0x4099a957
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0xbdc94984,a1+0x38=0x3fd4ca67,a1+0x90=0x4015a436,a2+0=0x4092f08e,a1+0x94=0xc09769f2,a2+4=0xbfebf4a4,a1+0x98=0x404d6413,a2+8=0xc02f1b62
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0x3ff04a41,a1+0x38=0x403a3aea,a1+0x90=0x40841a07,a2+0=0xc09f2708,a1+0x94=0x3f9d6f84,a2+4=0x4016d552,a1+0x98=0x3e98229b,a2+8=0x40000c9c
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0xc0142e7e,a1+0x38=0x40159791,a1+0x90=0xc0351c06,a2+0=0x4024de8f,a1+0x94=0x3e502725,a2+4=0xc0041fe9,a1+0x98=0xbfea605b,a2+8=0xc000de5f
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0x3ff97e8c,a1+0x38=0x3f9f2841,a1+0x90=0xc05bbe63,a2+0=0xc0034261,a1+0x94=0x400f4d9c,a2+4=0xbf2f74ee,a1+0x98=0xc05b1e87,a2+8=0x400c97da
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0xbf0b5eb9,a1+0x38=0x404b6c6e,a1+0x90=0xc088ae41,a2+0=0xc088ae41,a1+0x94=0x408a25fb,a2+4=0x408a25fb,a1+0x98=0x40533319,a2+8=0x40533319
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0xc01408a6,a1+0x38=0x402bec5a,a1+0x90=0x4094dd30,a2+0=0x3ef4af04,a1+0x94=0xbfce8dc1,a2+4=0x40376620,a1+0x98=0xbe9cf44e,a2+8=0xbf91fee9
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0xbe6f2095,a1+0x38=0x4075bf67,a1+0x90=0xbff00e1c,a2+0=0xbe8df307,a1+0x94=0xbff9b7be,a2+4=0xc02693b1,a1+0x98=0x4084a669,a2+8=0xc01c14e9
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0xbd1fb927,a1+0x38=0x4012b0c9,a1+0x90=0xbf78c1b7,a2+0=0xbfffcc05,a1+0x94=0xc0829d98,a2+4=0xc0952a16,a1+0x98=0x404d612a,a2+8=0xc09edeb8
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0x40360837,a1+0x38=0x3ff55183,a1+0x90=0x3fe352c7,a2+0=0xc054a9a5,a1+0x94=0x4087760c,a2+4=0x3fdee0d4,a1+0x98=0x402a2320,a2+8=0xc04135fb
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0,a1+0xac=0xbe42409a,a1+0x38=0x3fdd8bd0,a1+0x90=0xbdba375d,a2+0=0xbdba375d,a1+0x94=0x3fa36d1a,a2+4=0x3fa36d1a,a1+0x98=0xbe8bf2ad,a2+8=0xbe8bf2ad
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=a1+0x60=0x3f800000,a1+0xac=0x3f267b7a,a1+0x38=0x403590cb,a1+0x90=0xbded602a,a2+0=0x3ffe83c0,a1+0x94=0xbfd06415,a2+4=0x40427aaf,a1+0x98=0x3fd835e1,a2+8=0x404079d5
