#include "port/types.h"
extern "C" void fn_802FD048(void* o, int x, float f);
extern "C" const float lbl_803D5278[];
struct Ring { GP(GP(void)) a; S32 n; };
extern "C" void fn_802FC0DC(GP(Ring)* o, int x) {
    float f = lbl_803D5278[0];
    unsigned n = (*o)->n;
    unsigned i = 0;
    while (i < n) {
        int k = i; unsigned nx = i + 1;
        Ring* r = *o; int m = r->n;
        while (k < 0) k += m;
        GP(void)* a = r->a;
        while (k >= m) k -= m;
        fn_802FD048(a[k], x, f);
        i = nx;
    }
}
