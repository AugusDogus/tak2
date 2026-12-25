#include "port/types.h"
#include "game/vtab.h"
struct B { char pad[0x60]; VS8(a) VS8(b) VS8(c) virtual float S24(void*); };
struct A;
extern "C" {
void* fn_80267170(A*, int);
void* fn_80267200(A*, void*);
void* fn_802671CC(A*, void*);
void* fn_80267950(void*);
int fn_80267608(A*, void*, float, void*, float);
}
extern "C" void* fn_802674D0(A* a, B* b, int c, void* d) {
    float best = 0.0f;
    void* bz = 0;
    for (void* it = fn_80267200(a, fn_80267170(a, c)); it; it = fn_80267200(a, fn_802671CC(a, it))) {
        float f = b->S24(fn_80267950(it));
        if (fn_80267608(a, it, f, bz, best)) {
            best = f;
            bz = it;
        }
    }
    if (!d) return bz;
    float f = b->S24(fn_80267950(fn_80267200(a, d)));
    if (fn_80267608(a, bz, best, d, f)) return bz;
    return 0;
}
