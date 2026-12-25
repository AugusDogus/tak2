#include "port/types.h"
struct G { U32 v; U32 a[3]; S32 n; };
extern "C" { extern G lbl_803D6DE0; }
extern "C" void fn_80273A2C(void)
{
    lbl_803D6DE0.a[lbl_803D6DE0.n++] = lbl_803D6DE0.v;
}
