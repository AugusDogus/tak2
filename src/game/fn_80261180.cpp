#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_8040578C;
int fn_80260930(void* o, float, int a, int b, float, int c, int d, int e, int f);
}
// Forwards with the arguments rotated and the global last.
extern "C" int fn_80261180(char* o, int a, int b, int c, int d, int e, float pf1, float pf2)
{
    return fn_80260930(o, pf1, a, e, pf2, b, c, d, lbl_8040578C);
}
