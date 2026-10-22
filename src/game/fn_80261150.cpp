#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_8040578C;
void fn_80260930(void* o, int a, int b, int c, int d, int e, int f, float, float);
}
// Forwards with the global and three zeros.
extern "C" void fn_80261150(char* o, int a, int b, float pf1, float pf2)
{
    fn_80260930(o, a, b, 0, 0, 0, lbl_8040578C, pf1, pf2);
}
