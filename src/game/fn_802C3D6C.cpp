#include "port/types.h"
#include "game/vtab.h"
struct V { F32 a; F32 b; };
struct O { char a[0x60]; F32 f60; char b[4]; F32 f68; };
extern "C" int fn_802C3D6C(O* o, S32* out)
{
    *out = 0;
    F32* d = (F32*)(out + 1);
    float a = o->f60;
    float b = o->f68;
    d[0] = a;
    d[2] = a;
    d[1] = b;
    d[3] = b;
    return 1;
}
