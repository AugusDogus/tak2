#include "port/types.h"
extern "C" {
extern F32 lbl_8037ECA0[];
int fn_8020CA40(void);
}
// Random float: the integer generator scaled by the constant.
extern "C" float fn_8020CA60(void)
{
    return (float)fn_8020CA40() * lbl_8037ECA0[0];
}
