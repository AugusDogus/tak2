#include "port/types.h"
extern "C" float fn_801CDF9C(void* rng, float x);
// A random float between a and b.
extern "C" float fn_801CDFCC(void* rng, float a, float b)
{
    float r;
    if (a > b)
        r = b + fn_801CDF9C(rng, a - b);
    else
        r = a + fn_801CDF9C(rng, b - a);
    return r;
}
