// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0,a1+0x2c=0x40a00000 PPC_ARGS=f1=1.0
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0x40a00000,a1+0x2c=0x3f800000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0x40a00000,a1+0x2c=0x3f800000 PPC_ARGS=f1=10.0
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0x40a00000,a1+0x2c=0x41000000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0x40a00000,a1+0x2c=0x41000000 PPC_ARGS=f1=10.0
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0x40a00000,a1+0x2c=0x40a00000 PPC_ARGS=f1=1.0
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0xc0a00000,a1+0x2c=0xc1000000 PPC_ARGS=f1=1.0
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0xc0a00000,a1+0x2c=0xc0000000 PPC_ARGS=f1=1.0
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0xc0a00000,a1+0x2c=0xc0a00000 PPC_ARGS=f1=10.0
// ppcdiff-run: PPC_POKE=a1+0x8c=0,a1+0x30=0x3f800000,a1+0x28=0xc0a00000,a1+0x2c=0xc0400000 PPC_ARGS=f1=10.0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=2
#include "port/types.h"
extern "C" { extern F32 lbl_8037D148[]; extern F32 lbl_8037D14C[]; }
// Moves the value (+0x2c) toward the target (+0x28) at the rate (+0x30) over dt; returns the new value.
extern "C" float fn_801FF480(char* o, float dt)
{
    if (PORT_F(S32, o, 0x8c)) return PORT_F(F32, o, 0x28);
    float rate = PORT_F(F32, o, 0x30);
    if (!(__builtin_fabsf(rate) >= lbl_8037D148[0])) return PORT_F(F32, o, 0x2c);
    float tgt = PORT_F(F32, o, 0x28);
    float step = rate * dt;
    float cur = PORT_F(F32, o, 0x2c);
    if (tgt > lbl_8037D14C[0]) {
        if (cur < tgt) {
            cur = cur + step;
            if (cur > tgt) cur = tgt;
            return cur;
        }
        if (!(cur > tgt)) return cur;
    } else {
        if (!(cur > tgt)) {
            if (cur >= tgt) return cur;
            return tgt;
        }
    }
    cur = cur - step;
    if (cur < tgt) cur = tgt;
    return cur;
}
