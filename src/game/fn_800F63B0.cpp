// ppcdiff-run: PPC_ARGS=f1=0.0
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=1.0 PPC_POKE=a1+0xe0=0x43b40000
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=1.0 PPC_POKE=a1+0xe0=0xc3b40000
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=1.0 PPC_POKE=a1+0xe0=0x42c80000
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=1.0 PPC_POKE=a1+0xe0=0x45000000
#include "port/types.h"
extern "C" const F32 lbl_80406F88;   // degrees to radians
extern "C" const F32 lbl_80406F68;   // pi
extern "C" const F32 lbl_80406F6C;   // 2 pi
extern "C" const F32 lbl_80406F8C;   // radians to degrees
struct Spinner { char pad0[0x14]; U32 flags; char pad18[0xe0 - 0x18]; F32 angle; };
// Turns the spinner by rate * dt degrees (rate 0 resets it) and wraps the angle to -180..180.
extern "C" void fn_800F63B0(Spinner* p, float rate, float dt)
{
    if (rate != 0.0f) {
        p->angle += rate * dt;
        p->flags |= 0x200;
        p->flags &= ~0x4000000;
    } else {
        p->angle = 0.0f;
        p->flags &= ~0x200;
    }
    float d = p->angle * lbl_80406F88;
    if (d > 1000.0f || !(d >= -1000.0f)) d = 0.0f;
    while (d < -lbl_80406F68) d += lbl_80406F6C;
    while (d > lbl_80406F68) d -= lbl_80406F6C;
    p->angle = d * lbl_80406F8C;
}
