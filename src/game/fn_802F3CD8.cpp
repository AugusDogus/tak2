#include "port/types.h"
struct R { S32 k, a, b, c, d; };
struct O { R r[4]; S32 n; };
extern "C" void fn_802F3CD8(O* o) {
    for (int i = 0; i < o->n; i++) {
        R* a = &o->r[i];
        for (int j = i; j < o->n; j++) {
            R* b = &o->r[j];
            if (b->k < a->k) {
                R t = *a;
                *a = *b;
                *b = t;
            }
        }
    }
}
