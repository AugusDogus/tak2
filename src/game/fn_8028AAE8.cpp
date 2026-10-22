#include "port/types.h"
struct V { F32 x, y, z; };
extern "C" {
extern V lbl_80383A84;
void fn_802BA708(V*);
void fn_8028B0A0(void);
}
extern "C" void fn_8028AAE8(void)
{
    V a = lbl_80383A84;
    V b = a;
    fn_802BA708(&b);
    fn_8028B0A0();
}
