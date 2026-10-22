#include "port/types.h"
extern "C" { extern char lbl_80382458[]; void* fn_80269408(void* a, void* o); void* fn_8026884C(void* n); void fn_802685BC(void* n); void fn_8026A5CC(void* x, int a); void* fn_8026942C(void* a, void* o, void* n); void fn_802640AC(void* o, int a); }
struct O { char pad[0x24]; GP(void) p24; char pad2[0x14]; GP(char) vt; };
extern "C" void fn_802644B0(O* o, int a) {
    o->vt = lbl_80382458;
    void* n = fn_80269408(o->p24, o);
    while (n) {
        void* x = fn_8026884C(n);
        fn_802685BC(n);
        if (x) fn_8026A5CC(x, 3);
        n = fn_8026942C(o->p24, o, n);
    }
    fn_802640AC(o, a);
}
