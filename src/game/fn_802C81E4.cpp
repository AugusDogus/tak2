#include "port/types.h"
struct O { char pad[0x1a4]; S32 i1a4; S32 i1a8; char sub[0x19c]; char sub2[1]; };
extern "C" {
void fn_802D24E4(void*, int, int, int, int, int);
void fn_802D7018(void*, int);
}
extern "C" void fn_802C81E4(O* o, int a, int b, int c, int d)
{
    fn_802D24E4(o->sub - 0 + 0, b, c, 0, 1, 1);
    fn_802D7018((char*)o + 0x348, a);
    o->i1a8 = d;
    o->i1a4 = c;
}
