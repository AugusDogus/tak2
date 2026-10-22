#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x12c]; F32 f12c; F32 f130; F32 f134; };
extern "C" int fn_802E8418(int u, O* o, float a, float b)
{
    if (!o) return 0;
    float c = o->f12c;
    if (c == a) return 1;
    float d = a - c;
    o->f134 = a;
    o->f130 = d / b;
    return 1;
}
