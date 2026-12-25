#include "port/types.h"
struct Slot { S32 used; S32 a; S32 b; };
extern "C" { extern Slot lbl_803D6B98[]; }
extern "C" void fn_80299138(int i, int a, int b)
{
    lbl_803D6B98[i].used = 1;
    lbl_803D6B98[i].a = a;
    lbl_803D6B98[i].b = b;
}
