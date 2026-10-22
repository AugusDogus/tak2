#include "port/types.h"
extern "C" {
extern F32 lbl_8037CBC4[];
int fn_801E2348(void* o, int a, float);
int fn_801E236C(void* o, int a, int b, float);
}
// Dispatches on the value at +0x534.
extern "C" int fn_801E4F50(char* o, int a, float pf1)
{
    if (PORT_F(F32, o, 0x534) < lbl_8037CBC4[0])
        return fn_801E236C(o, a, 5, pf1);
    return fn_801E2348(o, a, pf1);
}
