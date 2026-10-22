#include "port/types.h"
extern "C" { extern char lbl_8038B198[]; extern char lbl_8038B4E0[]; extern char lbl_80384500[]; void fn_802BD880(void* p, int a); void fn_802C0BD8(void* p, int a); void fn_8029B3C8(void* p, int a); void fn_801BAC74(void* p); }
struct O { GP(char) vt; char pad[0x3c]; GP(void) p40; GP(void) p44; };
extern "C" void fn_802F6408(O* o, int a) {
    o->vt = lbl_8038B198;
    fn_802BD880((char*)o + 0x4c, 2);
    fn_802C0BD8((char*)o + 0x48, 2);
    o->vt = lbl_8038B4E0;
    fn_8029B3C8(o->p40, 0);
    fn_801BAC74(o->p40);
    fn_801BAC74(o->p44);
    o->vt = lbl_80384500;
    if (a & 1) delete o;
}
