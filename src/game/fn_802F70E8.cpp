#include "port/types.h"
struct Big { char d[0x28]; };
struct Ring { GP(GP(void)) a; S32 n; };
struct O { char pad[0x1c]; GP(Ring) r; };
extern "C" Big* fn_802F5978(Big* b, void* a);
extern "C" Big* fn_802F70E8(O* o, int k) {
    Big* b = new Big;
    Ring* r = o->r; int n = r->n;
    while (k < 0) k += n;
    GP(void)* a = r->a;
    while (k >= n) k -= n;
    return fn_802F5978(b, a[k]);
}
