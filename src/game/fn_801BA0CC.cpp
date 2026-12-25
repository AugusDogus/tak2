#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
struct Heap;
struct Heap {
    char p0[0xc];
    U32 flags;     // +0xc
    char p10[0xc];
    GFN(U32*, alloc, (Heap*, int, int));        // +0x1c
    GFN(U32*, init, (Heap*, U32*, int, int));   // +0x20
    S32 low;       // +0x24
};
extern "C" {
extern char lbl_803D49A0[]; extern GP(Heap) lbl_80405F2C;
void fn_8019DD60(void*); void fn_8019DE3C(void*);
int fn_801BA314(int); void fn_801BB860(Heap*); int fn_801BA05C(Heap*); unsigned fn_801BD3EC(U32*);
}
#define TRAP() asm volatile (".long 1")
#define ASSERT(c) do { if (!(c)) TRAP(); } while (0)
#define TRACE() do { } while (0)   // compiled out
#define LOCK() do { fn_8019DD60(lbl_803D49A0); } while (0)
#define UNLOCK() do { fn_8019DE3C(lbl_803D49A0); } while (0)
// p = first aligned word behind the header of b; the skipped words are filled with -1
#define PAYLOAD(p, b) do { p = b + 1; unsigned mask = fn_801BD3EC(b); while ((unsigned)PORT_ADDR(p) & mask) *p++ = 0xffffffff; } while (0)
static inline U32* Get(int size, int align) {
    U32* b = lbl_80405F2C->alloc(lbl_80405F2C, size, align);
    if (!b) fn_801BB860(lbl_80405F2C);
    TRACE();
    return b;
}
// Heap allocate size bytes with the given alignment through the current heap's callbacks.
extern "C" U32* fn_801BA0CC(int size, int align) {
    int error = 0;
    LOCK();
    ASSERT(!error);   // always true, but its test splits the first block
    ASSERT(size != -1);
    ASSERT(size != 0);
    if ((unsigned)size < 0x3c) size = 0x3c;
    if (size & 3) size += 4 - (size & 3);
    align = fn_801BA314(align);
    U32* blk = Get(size, align);
    if (!blk) {
        UNLOCK();
        return 0;
    }
    U32* b = lbl_80405F2C->init(lbl_80405F2C, blk, size, align);
    if (lbl_80405F2C->flags & 1) {
        int used = fn_801BA05C(lbl_80405F2C);
        if (used < lbl_80405F2C->low) lbl_80405F2C->low = used;
    }
    U32* p;
    PAYLOAD(p, b);
    ASSERT(b);
    ASSERT(b);
    if (!p) { TRAP(); TRAP(); }
    UNLOCK();
    return p;
}
