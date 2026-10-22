#include "port/types.h"
// ppcdiff: vfill=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.75 PPC_RETF=fn_8026BB1C=2.0,fn_8030BE18=3.0 PPC_RET=fn_8026BB24=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.75 PPC_RETF=fn_8026BB1C=2.0,fn_8030BE18=3.0 PPC_RET=fn_8026BB24=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.75 PPC_RETF=fn_8026BB1C=2.0,fn_8030BE18=0.0
// ppcdiff-run: PPC_SEEDSTUB=1
#include "game/vtab.h"
struct V3 { F32 x, y, z; };
struct W { char pad[0x14]; VS1(a) virtual V3 S1(float); };
extern "C" {
extern const F32 lbl_80382DB8[];
float fn_8026BB1C(W*);
int fn_8026BB24(W*);
float fn_8030BE18(float);
void fn_801BDA74(V3*, V3*, int);
}
extern "C" void fn_8026F1CC(W* w, float step)
{
    int n = (int)fn_8030BE18(fn_8026BB1C(w) / step);
    for (int i = 0; i < n;) {
        V3 a = w->S1((float)i * step);
        i++;
        float b = (float)i * step;
        V3 c = w->S1(b);
        if (b > fn_8026BB1C(w)) {
            if (fn_8026BB24(w))
                c = w->S1(lbl_80382DB8[0]);
            else
                c = w->S1(fn_8026BB1C(w));
        }
        fn_801BDA74(&a, &c, 5);
    }
}
