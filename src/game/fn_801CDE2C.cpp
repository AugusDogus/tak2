#include "port/types.h"
extern "C" int rand(void);        // rand
// Seed ctor: v, or a random value when v is -1.
extern "C" S32* fn_801CDE2C(S32* s, int v)
{
    if (v == -1) *s = rand();
    else *s = v;
    return s;
}
