#include "port/types.h"
struct Slot { S32 used; S32 a; S32 b; };
extern "C" { extern Slot lbl_803D6B98[]; }
extern "C" void fn_80299160(int i)
{
    lbl_803D6B98[i].used = 0;
    lbl_803D6B98[i].a = 0;
    lbl_803D6B98[i].b = 0;
}
