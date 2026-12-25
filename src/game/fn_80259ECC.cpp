// ppcdiff-run: PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
struct SurfaceMap {
    char pad[4];
    GP(void) defSurf;
    char pad8[4];
    S32 defIdx;
    S32 first;
    S32 last;
    S32 wrapped;
    GP(void) table[64];
    int Has(int i) { return wrapped ? (i >= last && i <= first) : (i >= last || i <= first); }
};

void* fn_80259ECC(SurfaceMap* self, int a, int b, int idx) {
    if (idx < 0) {
        idx = self->defIdx;
        if (idx < 0) return self->defSurf;
    }
    if (self->wrapped ? (idx < self->last || idx > self->first) : (idx < self->last && idx > self->first)) return self->defSurf;
    return self->table[idx & 0x3F];
}
}
