#include "port/types.h"
extern "C" {
extern const F32 lbl_8037B248[];
int fn_801CDE70(int);
}
// A random integer from fn_801CDE70 scaled to a float by the constant lbl_8037B248.
extern "C" float fn_801CDF4C(int pa3)
{
    return (float)fn_801CDE70(pa3) * lbl_8037B248[0];
}
