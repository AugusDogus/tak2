#include "port/types.h"
extern "C" float fn_8020CB24(float f);
// Random float between a and b (a when b <= a).
extern "C" float Random__FloatRange(float a, float b)
{
    float r;
    if (a < b) r = a + fn_8020CB24(b - a);
    else r = a;
    return r;
}
