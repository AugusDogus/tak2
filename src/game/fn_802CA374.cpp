#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x10]; GP(void) vt; char b[0x24c]; S32 a260[18]; S32 a2a8[18]; S32 a2f0[18]; S32 a338[18]; S32 a380[0]; char c[0x30]; S32 a3b0[18]; S32 a3f8[18]; S32 v440; S32 v444; S32 v448; S32 v44c; S32 v450; S32 v454; };
extern "C" {
extern char GameMenu__vtable[];
extern S32 lbl_8040592C;
int BaseMenu__Construct(O* o);
int CMenuItem_ctor(void* p);
int fn_802C68A4(void* p);
}
extern "C" O* GameMenu__ctor(O* o)
{
    BaseMenu__Construct(o);
    o->vt = GameMenu__vtable;
    CMenuItem_ctor((char*)o + 0xc4);
    fn_802C68A4((char*)o + 0x380);
    o->v444 = 0;
    o->v450 = 0;
    o->v454 = 0;
    for (int i = 0; i < 18; i++) {
        o->a260[i] = 0;
        o->a2a8[i] = 0;
        o->a2f0[i] = 0;
        o->a338[i] = 0;
        o->a3b0[i] = 0;
        o->a3f8[i] = 0;
    }
    lbl_8040592C += 0x458;
    return o;
}
