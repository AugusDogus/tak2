#include "port/types.h"
extern "C" void fn_8027B758(int a, int b, int c, int d);
struct P { char pad[0x78]; S32 p78; };
struct O { S32 pad; S32 n; S32 pad2; GP(P) p; };
extern "C" void fn_8028060C(O* o, int b, int c, int d) {
    int i = 0;
    fn_8027B758(o->p->p78, b, c, d);
    while (i < o->n) { i++; fn_8027B758(o->p->p78, b, c, 1); }
}
