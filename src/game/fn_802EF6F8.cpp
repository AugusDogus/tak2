#include "port/types.h"
extern "C" void fn_802EF760(void* a, void* b, char* c);
struct P { char pad[0x58]; GP(char) arr; S32 n; };
extern "C" void LeafSystem__UpdateSpawners(void* o, P* p) {
    int i = 0;
    if (i < p->n) {
        int off = 0;
        do { i++; fn_802EF760(o, p, p->arr + off); off += 0x1c0; } while (i < p->n);
    }
}
