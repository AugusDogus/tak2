#include "port/types.h"
struct Big { char d[0xb48]; };
struct O { char pad[0x164]; GP(void) p; };
extern "C" {
void* fn_802D11D8(void*);
void fn_802D1590(void*, O*);
void fn_802D17F4(void*, int);
void fn_802D1F1C(void*);
}
extern "C" void Sphere__EnsureAnimSet(O* o, int a)
{
    if (!o->p) {
        o->p = fn_802D11D8(new Big);
        if (!o->p) return;
        fn_802D1590(o->p, o);
        fn_802D17F4(o->p, a);
        if (!o->p) return;
    }
    fn_802D1F1C(o->p);
}
