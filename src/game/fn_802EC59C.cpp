#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xc]; S32 vc; };
extern "C" int fn_80273AA0(int a, int b, int c);
extern "C" int fn_802EC59C(O* o, int p)
{
    int r = 0;
    if (!p) { return r; } else { 
        o->vc = fn_80273AA0(p, 0, 0);
        r = 0;
        if (!o->vc) { return r; } else { r = 1; return r; } }
}
