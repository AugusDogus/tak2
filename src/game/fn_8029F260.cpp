#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803831D4[];
int fn_80274F60(int a, char* b, int c, int d);
void fn_8029F2C0(int r);
}
extern "C" void fn_8029F260(int v)
{
    int r = fn_80274F60(0x82, lbl_803831D4, v, 0);
    if (!r) r = fn_80274F60(0x86, lbl_803831D4, v, 0);
    fn_8029F2C0(r);
}
