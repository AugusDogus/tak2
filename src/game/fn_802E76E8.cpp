#include "port/types.h"
#include "game/vtab.h"
struct EB { char d[0]; };
struct E { VS1(f0) virtual void s1(); };
struct Ring { GP(GP(E)) a; S32 n; };
struct O { S32 p0; GP(Ring) r; };
extern "C" void fn_802E76E8(O* o) {
    unsigned n = o->r->n;
    unsigned i = 0;
    while (i < n) {
        int k = i; unsigned nx = i + 1;
        Ring* r = o->r; int m = r->n;
        while (k < 0) k += m;
        GP(E)* a = r->a;
        while (k >= m) k -= m;
        E* e = a[k];
        e->s1();
        i = nx;
    }
}
