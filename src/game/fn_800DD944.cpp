#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#include "game/fcmp.h"
struct Body {
    char pad[0x30];
    VS8(a) VS8(b) VS1(c)
    virtual void Moved();                // slot 17
    VS8(d) VS8(e) VS2(f)
    virtual char* Parts();               // slot 36
};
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
    volatile float t = a * b;
    return t;
}
static inline float Len(float x, float y, float z) { return fn_8018CF54(Mulf(x, x) + Mulf(y, y) + Mulf(z, z)); }
// Contact response of a constraint f(c, point, normal, depth): remove the velocity component along the normal from
// the body (c+0x11c), restore part of the lost speed (factor at c+0 -> +0x94), push the body out along the normal by
// the depth plus a clamped margin (5% of depth, 0.001..0.1), and move the attached points (body vcall 36) with it.
extern "C" void fn_800DD944(char* c, Vec3f* point, Vec3f* nrm, float depth)
{
    char* b = F(GP(char), c, 0x11c);
    float dot = Mulf(nrm->x, F(F32, b, 0x64)) + Mulf(nrm->y, F(F32, b, 0x68)) + Mulf(nrm->z, F(F32, b, 0x6c));
    float s0 = Len(F(F32, b, 0x64), F(F32, b, 0x68), F(F32, b, 0x6c));
    float px = Mulf(nrm->x, dot), py = Mulf(nrm->y, dot), pz = Mulf(nrm->z, dot);
    b = F(GP(char), c, 0x11c);
    float nx = F(F32, b, 0x64) - px, ny = F(F32, b, 0x68) - py, nz = F(F32, b, 0x6c) - pz;
    F(F32, b, 0x64) = nx;
    F(F32, b, 0x68) = ny;
    F(F32, b, 0x6c) = nz;
    b = F(GP(char), c, 0x11c);
    float vx = F(F32, b, 0x64), vz = F(F32, b, 0x6c), vy = F(F32, b, 0x68);
    float s1 = Len(vx, vy, vz);
    float target = (s1 - s0) * F(F32, F(GP(char), c, 0), 0x94) + s0;
    float len = Len(vx, vy, vz);
    if (!Tiny(len, 1.0f)) {
        float inv = 1.0f / len;
        vx = Mulf(vx, inv);
        vz = Mulf(vz, inv);
        vy = Mulf(vy, inv);
    }
    vx = Mulf(vx, target);
    vy = Mulf(vy, target);
    vz = Mulf(vz, target);
    b = F(GP(char), c, 0x11c);
    F(F32, b, 0x64) = vx;
    F(F32, b, 0x6c) = vz;
    F(F32, b, 0x68) = vy;
    float push = Mulf(depth, 0.05f);
    float p2 = 0.1f;
    if (!OGe(push, 0.1f))
        p2 = push;
    float p3 = 0.001f;
    if (!OLe(p2, 0.001f))
        p3 = p2;
    float d2 = depth + p3;
    F32 ms[3];
    ms[2] = Mulf(nrm->z, d2);
    ms[0] = Mulf(nrm->x, d2);
    ms[1] = Mulf(nrm->y, d2);
    const volatile F32* m = ms;
    b = F(GP(char), c, 0x11c);
    float qx = F(F32, b, 0x34) + m[0], qy = F(F32, b, 0x38) + m[1], qz = F(F32, b, 0x3c) + m[2];
    F(F32, b, 0x34) = qx;
    F(F32, b, 0x38) = qy;
    F(F32, b, 0x3c) = qz;
    ((Body*)F(GP(char), c, 0x11c))->Moved();
    char* parts = ((Body*)F(GP(char), c, 0x11c))->Parts();
    if (parts != 0) {
        for (U32 i = 0; i < F(U32, parts, 0xc); i++) {
            char* pt = F(GP(char), F(GP(char), parts, 8) + i * 0x5c, 0x28);
            float ax = F(F32, pt, 0) + m[0], ay = F(F32, pt, 4) + m[1], az = F(F32, pt, 8) + m[2];
            F(F32, pt, 0) = ax;
            F(F32, pt, 8) = az;
            F(F32, pt, 4) = ay;
        }
    }
}
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.0 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=3,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.0 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=1,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.01 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=0,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=1.5 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=0,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=1.5 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=1,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.0 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=3,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.01 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=0,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.01 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=0,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.01 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=3,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.0 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=1,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
