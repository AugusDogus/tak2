#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xc]; S32 vc; };
extern "C" int dblLoad(int a, int b, int c);
extern "C" int fn_802EC59C(O* o, int p)
{
    int r = 0;
    if (!p) { return r; } else { 
        o->vc = dblLoad(p, 0, 0);
        r = 0;
        if (!o->vc) { return r; } else { r = 1; return r; } }
}
