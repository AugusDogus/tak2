#include "port/types.h"
extern "C" {
extern F32 lbl_8037ECB0[];
float fn_8020CA60(void);
}
// Constant minus twice the random float.
extern "C" float fn_8020CAB0(void)
{
    float r = fn_8020CA60();
    return lbl_8037ECB0[0] - (r + r);
}
