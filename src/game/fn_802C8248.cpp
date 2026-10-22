#include "port/types.h"
struct O { char pad[0x19c]; S32 i19c; char pad2[4]; S32 i1a4; S32 i1a8; char sub[1]; };
extern "C" {
void fn_802D2B44(void*);
void fn_802D2FB0(void*, int, int, int, int);
}
extern "C" void fn_802C8248(O* o)
{
    fn_802D2B44(o);
    int a = o->i1a4;
    if (!o->i19c) a = o->i1a8;
    fn_802D2FB0(o->sub, a, 0, 1, 1);
}
