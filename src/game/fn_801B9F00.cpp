#include "port/types.h"
// A heap header, one of four in lbl_803D4900.
struct Heap {
    S32 f0, f4;
    GP(Heap) next;  // +0x8
    U32 flags;      // +0xc
    U32 base, size; // +0x10
    S32 f18, f1c, f20;
};
extern "C" {
extern GP(Heap) gFreeMemPools; extern GP(Heap) gMemPoolList; extern GP(Heap) gCurMemPool; extern S32 lbl_8040563C; extern S32 lbl_803A6AD4[];
void fn_801BA518(Heap*, unsigned, unsigned); void MemHeap__SetLowWaterTracking(Heap*, int);
}
// Create a heap object over [base, base+size): takes a header from the free list, links it into
// the heap list, and registers the region in chunks of at most 64 MB.
extern "C" Heap* MemPool_Create(unsigned base, unsigned size, unsigned a, int b) {
    Heap* h = gFreeMemPools;
    if (!h) asm volatile (".long 1");
    gFreeMemPools = h->next;
    if (gMemPoolList) {
        Heap* t = gMemPoolList;
        while (t->next) t = t->next;
        t->next = h;
    } else {
        gMemPoolList = h;
    }
    h->next = 0;
    h->flags = a;
    h->f18 = b;
    h->base = base;
    h->size = size;
    unsigned p = base;
    unsigned rem = size;
    if (rem) {
        do {
            unsigned chunk = rem;
            if (rem > 0x4000000) chunk = 0x4000000;
            fn_801BA518(h, p, chunk);
            rem -= chunk;
            if (rem == 0) break;
            p += chunk;
            p += 0x100;
            if (rem > 0xff) {
                rem -= 0x100;
                if (rem < 0x3c) rem = 0;
            } else {
                rem = 0;
            }
        } while (rem);
    }
    h->f20 = lbl_8040563C;
    h->f1c = lbl_803A6AD4[0];
    if (!gCurMemPool) gCurMemPool = h;
    MemHeap__SetLowWaterTracking(h, 0);
    return h;
}
