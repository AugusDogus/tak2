#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x10]; GP(void) vt; char b[0x24c]; S32 a260[18]; S32 a2a8[18]; S32 a2f0[18]; S32 a338[18]; S32 a380[0]; char c[0x30]; S32 a3b0[18]; S32 a3f8[18]; S32 v440; S32 v444; S32 v448; S32 v44c; S32 v450; S32 v454; };
extern "C" {
extern char lbl_803876C0[];
extern S32 lbl_8040592C;
void fn_802C94C0(O* o);
void fn_802D208C(void* p);
void fn_802C68A4(void* p);
}
extern "C" O* fn_802CA374(O* o)
{
    fn_802C94C0(o);
    o->vt = lbl_803876C0;
    fn_802D208C((char*)o + 0xc4);
    fn_802C68A4((char*)o + 0x380);
    int n = 18;
    int z = 0;
    o->v454 = z;
    o->v444 = z;
    int zz = 0;
    o->v450 = z;
    S32* p = o->a3f8;
    do {
        p[-102] = zz;
        p[-84] = zz;
        p[-66] = zz;
        p[-48] = zz;
        p[-18] = zz;
        p[0] = zz;
        p++;
    } while (--n);
    lbl_8040592C = lbl_8040592C + 0x458;
    return o;
}
