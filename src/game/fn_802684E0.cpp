#include "port/types.h"
extern "C" { void fn_80262554(void* p, int a); void fn_80262AC0(void* p, void* q); void fn_80268564(void* o, int a); }
struct P { char pad[0x14]; GP(void) q; };
struct O { char pad[8]; GP(P) p; char pad2[0x14]; S32 s; };
extern "C" void fn_802684E0(O* o, int a) {
    if (o->p) {
        fn_80262554(o->p, 1);
        P* q = o->p;
        fn_80262AC0(q->q, q);
        o->p = 0;
    }
    o->s = 2;
    fn_80268564(o, a);
}
