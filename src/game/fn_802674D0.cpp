#include "port/types.h"
#include "game/vtab.h"
struct B { char pad[0x60]; VS8(a) VS8(b) VS8(c) virtual float S24(void*); };
struct A;
extern "C" {
extern const F32 lbl_80381E38[];
void* fn_80267170(A*, int);
void* fn_80267200(A*, void*);
void* fn_802671CC(A*, void*);
void* fn_80267950(void*);
int fn_80267608(A*, void*, void*, float, float);
}
extern "C" void* fn_802674D0(A* a, B* b, int c, void* d) {
    float best = lbl_80381E38[0];
    void* bz = 0;
    void* x = fn_80267170(a, c);
    void* it;
    while ((it = fn_80267200(a, x)) != 0) {
        float f = b->S24(fn_80267950(it));
        if (fn_80267608(a, it, bz, f, best)) {
            best = f;
            bz = it;
        }
        x = fn_802671CC(a, it);
    }
    if (d) {
        float f = b->S24(fn_80267950(fn_80267200(a, d)));
        return fn_80267608(a, bz, d, best, f) ? bz : 0;
    }
    return bz;
}
