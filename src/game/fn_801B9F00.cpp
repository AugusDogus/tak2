// ppcdiff-run: PPC_ARGS=a1=0x90000000,a2=0x5000000,a3=1,a4=2 PPC_POKE=0x80405F30=0x92000000,0x92000008=0,0x80405F34=0
// ppcdiff-run: PPC_ARGS=a1=0x90000000,a2=0x4000150,a3=1,a4=2 PPC_POKE=0x80405F30=0x92000000,0x92000008=0x92100000,0x80405F34=0x92200000,0x92200008=0
// ppcdiff-run: PPC_ARGS=a1=0x90000000,a2=0x4000080,a3=1,a4=2 PPC_POKE=0x80405F30=0x92000000,0x92000008=0,0x80405F34=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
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
extern GP(Heap) lbl_80405F30; extern GP(Heap) lbl_80405F34; extern GP(Heap) lbl_80405F2C; extern S32 lbl_8040563C; extern S32 lbl_803A6AD4[];
void fn_801BA518(Heap*, unsigned, unsigned); void fn_801BAD28(Heap*, int);
}
// Create a heap object over [base, base+size): takes a header from the free list, links it into
// the heap list, and registers the region in chunks of at most 64 MB.
extern "C" Heap* fn_801B9F00(unsigned base, unsigned size, unsigned a, int b) {
    Heap* h = lbl_80405F30;
    if (!h) asm volatile (".long 1");
    lbl_80405F30 = h->next;
    if (lbl_80405F34) {
        Heap* t = lbl_80405F34;
        while (t->next) t = t->next;
        t->next = h;
    } else {
        lbl_80405F34 = h;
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
    if (!lbl_80405F2C) lbl_80405F2C = h;
    fn_801BAD28(h, 0);
    return h;
}
