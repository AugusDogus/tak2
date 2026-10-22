#include "port/types.h"
// ppcdiff-run: PPC_ARGS=f1=2.5,f2=2.0,f3=3.5,f4=2.0 PPC_POKE=a1+8=0x3f800000,a1+0x10=0x40000000,a1+0x14=0x3fd44395
// ppcdiff-run: PPC_ARGS=f1=2.5,f2=2.0,f3=5.5,f4=2.0 PPC_POKE=a1+8=0x3f800000,a1+0x10=0x40000000,a1+0x14=0x3fd44395
// ppcdiff-run: PPC_ARGS=f1=2.5,f2=2.0,f3=5.5,f4=3.0 PPC_POKE=a1+8=0x3f800000,a1+0x10=0x40000000,a1+0x14=0x3fd44395
// ppcdiff-run: PPC_ARGS=f1=-1.0,f2=0.0,f3=3.0,f4=4.0 PPC_POKE=a1+8=0x3f800000,a1+0x10=0x40000000,a1+0x14=0x3fc00000
// ppcdiff-run: PPC_ARGS=f1=3.0,f2=4.0,f3=-1.0,f4=0.0 PPC_POKE=a1+8=0x3f800000,a1+0x10=0x40000000,a1+0x14=0x3fc00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0,f3=0.5,f4=0.5 PPC_POKE=a1+8=0x3f800000,a1+0x10=0x40000000,a1+0x14=0x3fc00000
// ppcdiff-run: PPC_ARGS=f1=1.2,f2=2.1,f3=1.4,f4=2.3 PPC_POKE=a1+8=0x3f800000,a1+0x10=0x40000000,a1+0x14=0x3fc00000
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=5.0,f3=6.0,f4=7.0 PPC_POKE=a1+8=0x3f800000,a1+0x10=0x40000000,a1+0x14=0x3fc00000
// ppcdiff-run: PPC_ARGS=f1=-0.4,f2=1.0,f3=0.2,f4=1.5 PPC_POKE=a1+8=0x3f800000,a1+0x10=0x40000000,a1+0x14=0x3fc00000
// ppcdiff-run: PPC_ARGS=f1=2.0,f2=0.0,f3=3.0,f4=0.0 PPC_POKE=a1+8=0,a1+0x10=0,a1+0x14=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=0.5,f2=0.0,f3=3.0,f4=0.0 PPC_POKE=a1+8=0,a1+0x10=0,a1+0x14=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=-3.0,f2=0.0,f3=-2.0,f4=0.0 PPC_POKE=a1+8=0,a1+0x10=0,a1+0x14=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=1
extern "C" const float lbl_80384D58[];
struct O { char pad[8]; F32 x; char pad2[4]; F32 y; F32 r; };
extern "C" int fn_802C553C(O* o, float x1, float y1, float x2, float y2) {
    float dy = y2 - y1;
    float dx = x2 - x1;
    float ey = y1 - o->y;
    float ex = x1 - o->x;
    float c = ex * ex + ey * ey - o->r * o->r;
    float b = ex * dx + ey * dy;
    float a = dx * dx + dy * dy;
    float disc = b * b - a * c;
    if (!(disc >= lbl_80384D58[0])) return 0;
    if (!(b < lbl_80384D58[0])) return b * b <= disc;
    float s = a + b;
    int r = 0;
    if (s >= lbl_80384D58[0]) return 1;
    if (s * s > disc) return r;
    return 1;
}
