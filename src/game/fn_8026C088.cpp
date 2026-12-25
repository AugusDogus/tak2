#include "port/types.h"
extern "C" { void* Heap_New(unsigned n); void* PathGroup__Construct(void* m, int a, int b, int c); }
struct E { S32 pad; U32 f; };
struct O { char pad[8]; GP(E) t[32]; };
static inline GP(E)& Inline1(GP(E)* a, int b) { return a[b]; }
extern "C" int fn_8026C088(O* o, int a, unsigned mask, int c) {
    int slot = -1;
    for (int i = 0; i < 32; i++) {
        if (o->t[i]) { if (o->t[i]->f & mask) return 0; }
    }
    if (c == -1) return 0;
    int i = 0;
    int t1 = 0; if (o->t[t1] == 0) slot = 0;
    else {
        do {
            i++;
            if (i > 31) break;
            if (o->t[i] == 0) slot = i;
        } while (o->t[i] != 0);
    }
    if (slot == -1) return 0;
    int p1 = a; Inline1(o->t, slot) = (E*)PathGroup__Construct(Heap_New(0x10), a, mask, c);
    return 1;
}
