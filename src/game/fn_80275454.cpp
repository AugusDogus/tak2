#include "port/types.h"
struct G { char pad[0x14]; S32 i14; S32 i18; S32 i1c; };
extern "C" { extern G lbl_803D6DE0; }
extern "C" int fn_80275454(int a, int b)
{
    lbl_803D6DE0.i14 = a;
    lbl_803D6DE0.i18 = a;
    lbl_803D6DE0.i1c = b;
    return 1;
}
