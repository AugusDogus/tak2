#include "port/types.h"
struct O { S32 a; S32 b; F32 f8; F32 fc; };
extern "C" O* fn_802C6838(O* o, float x, float y)
{
    o->b = 0;
    o->f8 = x;
    o->fc = y;
    o->a = 0;
    return o;
}
