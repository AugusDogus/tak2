#include "port/types.h"
extern "C" float fn_801CDF4C(int);
// x times a random scale factor.
extern "C" float fn_801CDF9C(float x, int pa3)
{
    return fn_801CDF4C(pa3) * x;
}
