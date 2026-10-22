#include "port/types.h"
struct R { S32 k, a, b, c, d; };
struct O { char pad[0x50]; S32 n; };
extern "C" void fn_802F3CD8(O* o) {
    int i = 0;
    R* r = (R*)o;
    while (i < o->n) {
        int ni = i + 1;
        int j = i;
        if (j < o->n) {
            R* a = &r[i];
            R* b = a;
            do {
                if (b->k < a->k) {
                    R t = *a;
                    *a = *b;
                    *b = t;
                }
                j++;
                b++;
            } while (j < o->n);
        }
        i = ni;
    }
}
