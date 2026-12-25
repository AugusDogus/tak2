// ppcdiff-run: PPC_ARGS=a2=0,a3=4,a4=5,f1=1.0,f2=2.0,f3=3.0,f4=4.0
// ppcdiff-run: PPC_ARGS=a2=1,a3=5,a4=4,f1=1.0,f2=0.0,f3=3.0,f4=4.0
// ppcdiff-run: PPC_ARGS=a2=0,a3=3,a4=6,f1=1.0,f2=2.0,f3=0.0,f4=4.0
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" void fn_802EA668(void* p, float range, int n);
struct Wave {
    S32 mode;
    F32 f4, f8;
    GP(void) noise;
    S32 i10;
    void Set(int m, float a, float b) {
        if (a == 0.0f || b == 0.0f) m = 0;
        f8 = b;
        mode = m;
        f4 = a;
        if (m == 4 || m == 5) fn_802EA668(&noise, a, 0x80);
    }
};
struct Layer { char pad[0x2c]; Wave s0; Wave s1; char pad2[0x60 - 0x54]; };
struct O { char a[0x108]; Layer l[1]; };
extern "C" void fn_802E1F10(O* o, int i, int m0, float a, float b, float c, float d, int m1)
{
    o->l[i].s0.Set(m0, a, b);
    o->l[i].s1.Set(m1, c, d);
}
