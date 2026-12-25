#include "port/types.h"
extern "C" { extern S32 lbl_803D6A94[]; void fn_80239E6C(void* a, int b, int c, int d); void fn_8028060C(void* a, int b, int c, int d); }
struct T { char pad[0xc]; S32 c0c; };
struct U { char pad[0x94]; GP(T) p94; };
struct V { char pad[0x10]; S32 c10; };
struct O { char pad[0x80]; GP(U) p80; char pad2[0x10]; S32 c94; char pad3[8]; GP(void) pa0; GP(V) pa4; };
extern "C" int fn_8023CF50(O* o, int a, int b) {
    if (!o->c94) return 0;
    if (!(o->pa0 && o->p80->p94->c0c == lbl_803D6A94[0]) && !(o->pa4 && o->pa4->c10)) return 0;
    if (o->pa0) fn_80239E6C(o->pa0, a, b, 0);
    if (o->pa4) fn_8028060C(o->pa4, a, b, o->pa0 != 0);
    return 1;
}
