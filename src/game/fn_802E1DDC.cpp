// ppcdiff-run: PPC_ARGS=a2=6,f1=1.0,f2=2.0
// ppcdiff-run: PPC_ARGS=a2=4,f1=0.0,f2=1.0
// ppcdiff-run: PPC_ARGS=a2=5,f1=1.0,f2=0.0
// ppcdiff-run: PPC_ARGS=a2=5,f1=1.0,f2=2.0
// ppcdiff-run: PPC_ARGS=a2=3,f1=1.0,f2=2.0
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct S { S32 mode; F32 f4; F32 f8; };
struct O { char a[0x108]; S s; };
extern "C" {
extern F32 lbl_8038A05C[];
void fn_802EA668(void* p, float range, int n);
}
extern "C" void fn_802E1DDC(O* o, int mode, float a, float b)
{
    S* s = &o->s;
    float k = lbl_8038A05C[0];
    if (a == k || b == k) mode = 0;
    s->f8 = b;
    s->mode = mode;
    s->f4 = a;
    if ((unsigned)(mode - 4) <= 1) fn_802EA668((char*)s + 0xc, a, 0x80);
}
