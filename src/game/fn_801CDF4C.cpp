#include "port/types.h"
extern "C" {
extern const F32 lbl_8037B248[];
int Rand__Next(int);
}
// A random integer from Rand__Next scaled to a float by the constant lbl_8037B248.
extern "C" float fn_801CDF4C(int pa3)
{
    return (float)Rand__Next(pa3) * lbl_8037B248[0];
}
