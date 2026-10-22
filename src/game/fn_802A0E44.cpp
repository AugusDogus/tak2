#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_8028D150(int a, S32* o1, S32* o2);
int fn_802A0EB0(int a, int b, int c, int d, float f);
}
extern "C" int fn_802A0E44(int a, int c, int d, float f)
{
    int o1;
    int o2;
    int r;
    if (fn_8028D150(a, &o1, &o2)) r = fn_802A0EB0(o1, o2, c, d, f);
    else r = 0;
    return r;
}
