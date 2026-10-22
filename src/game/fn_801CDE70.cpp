#include "port/types.h"
extern "C" int fn_801CDE70(S32* r)
{
    int s = *r * 0x343fd + 0x269ec3;
    *r = s;
    return (unsigned)s >> 16 & 0x7fff;
}
