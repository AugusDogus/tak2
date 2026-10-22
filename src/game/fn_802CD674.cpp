#include "port/types.h"
extern "C" {
extern char lbl_80386820[];
void fn_802D208C(void*);
void fn_802D9A8C(void*);
void fn_802D2230(void*, void*);
void fn_802D3EEC(void*, int);
}
extern "C" char* fn_802CD674(char* o)
{
    char* a = o + 0x1a0;
    fn_802D208C(o);
    char* b = o + 0x2f10;
    *(GP(char)*)(o + 0x198) = lbl_80386820;
    fn_802D9A8C(a);
    fn_802D9A8C(b);
    fn_802D2230(o, a);
    fn_802D2230(a, b);
    fn_802D3EEC(o, 0);
    fn_802D3EEC(a, 0);
    *(S32*)(o + 0x19c) = 0;
    return o;
}
