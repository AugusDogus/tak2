// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
struct TypedArray { U16 count; U16 flags; S32 stride; };
struct PointerArray { U16 count; U16 flags; GP(void) items[1]; };
extern "C" void* fn_80275B34(TypedArray* t, int idx)
{
    if (t == 0) return 0;
    idx &= 0xffffff;
    switch (t->flags & 3) {
    case 1:
        return ((PointerArray*)t)->items[idx];
    case 2: {
        int header = 8;
        if (t->flags & 8) header = 16;
        return (char*)t + header + idx * t->stride;
    }
    default:
        return 0;
    }
}
