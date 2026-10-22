#include "port/types.h"
extern "C" {
extern char lbl_80387F18[];
void fn_802D208C(void*);
void fn_802D2230(void*, void*);
}
extern "C" char* fn_802C8530(char* o)
{
    char* a = o + 0x19c;
    fn_802D208C(o);
    char* b = o + 0x338;
    *(GP(char)*)(o + 0x198) = lbl_80387F18;
    char* c = o + 0x4d4;
    char* d = o + 0x670;
    fn_802D208C(a);
    fn_802D208C(b);
    fn_802D208C(c);
    fn_802D208C(d);
    fn_802D2230(o, a);
    fn_802D2230(o, b);
    fn_802D2230(o, c);
    fn_802D2230(a, d);
    *(S32*)(o + 0x80c) = 0;
    *(S32*)(o + 0x810) = 0;
    *(S32*)(o + 0x814) = 0;
    *(S32*)(o + 0x818) = 1;
    return o;
}
