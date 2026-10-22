#include "port/types.h"
extern "C" void fn_80300244(void* o, int x);
struct Ring { GP(GP(void)) a; S32 n; };
extern "C" void fn_802FC268(GP(Ring)* o, int x) {
    unsigned n = (*o)->n;
    unsigned i = 0;
    while (i < n) {
        int k = i; unsigned nx = i + 1;
        Ring* r = *o; int m = r->n;
        while (k < 0) k += m;
        GP(void)* a = r->a;
        while (k >= m) k -= m;
        fn_80300244(a[k], x);
        i = nx;
    }
}
