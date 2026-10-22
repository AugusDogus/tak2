#include "port/types.h"
struct R { GP(GP(void)) a; S32 n; };
struct O { char pad[0x20]; GP(R) r; };
extern "C" void* fn_802C4FD4(O* o, int k) {
    if (k < 0 || k >= o->r->n) return 0;
    R* r = o->r;
    int n = r->n;
    while (k < 0) k += n;
    GP(void)* a = r->a;
    while (k >= n) k -= n;
    return *(GP(void)*)((char*)(int)a + (k << 2));
}
