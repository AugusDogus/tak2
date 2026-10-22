// ppcdiff-run: PPC_ARGS=a2=0,a3=4,a4=5,f1=1.0,f2=2.0,f3=3.0,f4=4.0
// ppcdiff-run: PPC_ARGS=a2=1,a3=5,a4=4,f1=1.0,f2=0.0,f3=3.0,f4=4.0
// ppcdiff-run: PPC_ARGS=a2=0,a3=3,a4=6,f1=1.0,f2=2.0,f3=0.0,f4=4.0
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct S { S32 mode; F32 f4; F32 f8; char pad[8]; };
extern "C" {
extern F32 lbl_8038A064[];
void fn_802EA668(void* p, float range, int n);
}
extern "C" void fn_802E1F10(char* o, int i, int m0, float a, float b, float c, float d, int m1)
{
    S* p = (S*)(o + i * 0x60 + 0x134);
    float k = lbl_8038A064[0];
    if (a == k || b == k) m0 = 0;
    p->f8 = b;
    p->mode = m0;
    p->f4 = a;
    if ((unsigned)(m0 - 4) <= 1) fn_802EA668((char*)p + 0xc, a, 0x80);
    S* q = (S*)(o + i * 0x60 + 0x148);
    float k2 = lbl_8038A064[0];
    if (c == k2 || d == k2) m1 = 0;
    q->f8 = d;
    q->mode = m1;
    q->f4 = c;
    if ((unsigned)(m1 - 4) <= 1) fn_802EA668((char*)q + 0xc, c, 0x80);
}
