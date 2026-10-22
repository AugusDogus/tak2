#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
struct T { U16 count; U16 flags; U32 size; };
extern "C" char* fn_80275B34(T* t, int idx)
{
    if (!t) return 0;
    idx &= 0xffffff;
    switch (t->flags & 3) {
    case 1:
        return (char*)((S32*)t)[1 + idx];
    case 2: {
        int base = 8;
        if (t->flags & 8) base = 0x10;
        return (char*)t + base + idx * t->size;
    }
    default:
        return 0;
    }
}
