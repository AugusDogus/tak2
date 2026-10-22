#include "port/types.h"
#include "game/vtab.h"
extern "C" { void fn_80268914(void* o); int fn_80262948(int a); int fn_8026849C(void* o); void fn_802624F8(int a, int b); }
struct OB { char pad[8]; S32 c8, cc; char pad2[0x10]; S32 c20, c24, c28; char pad3[0x54 - 0x2c]; VS8(f0) VS3(f1) virtual void s11(); };
extern "C" int fn_80268854(OB* o, int a) {
    int s = o->c20;
    if (s == 3 || o->c8 == 0) { o->c24 = 0; return 0; }
    if (s == 1) fn_80268914(o);
    o->c20 = 1;
    o->s11();
    int r = fn_80262948(o->c8);
    int t = a + r;
    o->c28 = t;
    if (o->cc) o->c24 = t;
    int h = o->c8;
    fn_802624F8(h, fn_8026849C(o));
    return 1;
}
