// ppcdiff-run: PPC_POKE=a1+0x250=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0x538=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0x538=3,0x803C5D1C=0x100,0x803C5D20=0xff00
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000250=1,0x92000538=2,0x92000524=0x92100000,0x92000528=0x92200000,0x92100000=0x100,0x92200000=0x200,0x803C5D1C=0x100,0x803C5D20=0xff00
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000250=1,0x92000538=1,0x92000524=0x92100000,0x920002a4=0x3f000000,0x92000510=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000250=1,0x92000538=0xffffffff
// ppcdiff-plain: off the rider count +0x538 is random
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern U32 lbl_803C5D1C[2];              // class id / mask (light rider)
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
void fn_801E3D9C(void* o);
}
// Balance step of a seesaw-like prop (s, only while active, +0x250): when its heading (+0x2a4) changed, the tilt
// plane is rebuilt (normal (-sin, 0, -cos) in +0x514, offset +0x520 through its position). Each rider (+0x524,
// count +0x538) adds weight * distance to the torque +0x53c and weight * distance^2 to the inertia (base +0x4f4),
// with weight 4 for riders of class lbl_803C5D1C and 10 otherwise; the torque is then scaled by -9.81 / inertia
// and the current tilt (+0x70, +0x78) is remembered in +0x540 / +0x548.
extern "C" void fn_800A621C(char* s)
{
    if (F(S32, s, 0x250) == 0) return;
    fn_801E3D9C(s);
    float a = F(F32, s, 0x2a4);
    if (F(F32, s, 0x510) != a) {
        F(F32, s, 0x510) = a;
        float nx = -fn_8018D424(a);
        float nz = -fn_8018D25C(F(F32, s, 0x510));
        F(F32, s, 0x514) = nx;
        F(F32, s, 0x51c) = nz;
        F(F32, s, 0x518) = 0.0f;
        volatile float zero = 0.0f;              // the original adds a stored 0 for the y term
        float d = F(F32, s, 0x514) * F(F32, s, 0x34) + zero + nz * F(F32, s, 0x3c);
        F(F32, s, 0x520) = -d;
    }
    S32 n = F(S32, s, 0x538);
    F(F32, s, 0x53c) = 0.0f;
    float inertia = F(F32, s, 0x4f4);
    for (S32 i = 0; i < n; i++) {
        char* r = F(GP(char), s, 0x524 + i * 4);
        float w = 4.0f;
        if ((F(U32, r, 0) & lbl_803C5D1C[1]) != lbl_803C5D1C[0]) w = 10.0f;
        float d = F(F32, r, 0x34) * F(F32, s, 0x514) + F(F32, r, 0x38) * F(F32, s, 0x518) + F(F32, r, 0x3c) * F(F32, s, 0x51c) + F(F32, s, 0x520);
        float t = w * d;
        F(F32, s, 0x53c) = F(F32, s, 0x53c) + t;
        inertia = t * d + inertia;
    }
    F(F32, s, 0x540) = F(F32, s, 0x70);
    F(F32, s, 0x53c) = F(F32, s, 0x53c) * (-9.81f / inertia);
    F(F32, s, 0x548) = F(F32, s, 0x78);
}
