#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xf0]; GP(S32) s[4]; };
extern "C" int fn_802A5D84(O* o)
{
    int r = 0;
    int cnt = 4;
    S32* p = (S32*)o->s;
    do {
        if (*p++) r = 1;
    } while (--cnt);
    return r;
}
