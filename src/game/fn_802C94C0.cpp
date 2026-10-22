#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x10]; GP(void) vt; S32 v14; char b[0x6c]; GP(O) v84; GP(O) v88; GP(O) v8c; S32 v90; S32 v94; };
extern "C" {
extern char lbl_803878D8[];
void fn_802CC34C(O* o);
void fn_802D65E4(void* p);
void fn_802C9B18(O* o);
}
extern "C" O* fn_802C94C0(O* o)
{
    int n = 7;
    char* p = (char*)o + 0x18;
    fn_802CC34C(o);
    o->vt = lbl_803878D8;
    do {
        fn_802D65E4(p);
        p += 0xc;
    } while (n-- != 0);
    fn_802D65E4((char*)o + 0x78);
    int z = 0;
    o->v84 = o;
    o->v88 = o;
    o->v8c = o;
    o->v14 = z;
    o->v90 = z;
    o->v94 = z;
    fn_802C9B18(o);
    return o;
}
