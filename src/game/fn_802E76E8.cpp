#include "port/types.h"
#include "game/vtab.h"
struct E { VS1(f0) virtual void s1(); };
struct Ring {
    GP(GP(E)) a; S32 n;
    GP(E)& operator[](int k) {
        int m = n;
        while (k < 0) k += m;
        while (k >= m) k -= m;
        return a[k];
    }
};
struct O { S32 p0; GP(Ring) r; };
extern "C" void fn_802E76E8(O* o) {
    unsigned n = o->r->n;
    for (unsigned i = 0; i < n; i++) (*o->r)[i]->s1();
}
