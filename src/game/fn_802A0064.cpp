#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802A0064(F32* o, float a, float b, float c, float d, float e, float g)
{
    float c2 = (a + c) / e;
    float d2 = (b + d) / g;
    o[2] = c2;
    o[4] = c2;
    a = a / e;
    o[5] = d2;
    o[7] = d2;
    o[0] = a;
    o[6] = a;
    b = b / g;
    o[1] = b;
    o[3] = b;
}
