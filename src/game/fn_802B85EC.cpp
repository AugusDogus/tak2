#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803DAF40[];
void* fn_801BB8D8(unsigned n);
void* fn_802B7190(void* o, int a, int b, int c, int d);
void fn_801BBC00(void* l, void* p);
}
extern "C" void* fn_802B85EC(int a, int b, int c, int d)
{
    void* m = fn_801BB8D8(0x30);
    void* o = fn_802B7190(m, a, b, c, d);
    fn_801BBC00(lbl_803DAF40, o);
    return o;
}
