#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
extern "C" {
extern S32 lbl_80405634;
unsigned fn_801BD404(void*); int fn_801BD324(void*); int fn_801BD370(void*); void fn_801BA2A0(void*, void*);
}
struct B { U32 hdr; GP(B) next; GP(B) prev; };
static inline int Size(unsigned h) { unsigned s = h & 0x7ffffff; if (h & 0x4000000) s |= 0xf8000000; return s; }
static inline unsigned Pad(void* bp) { unsigned p = 0; unsigned u = fn_801BD404(bp); unsigned ad = (unsigned)bp + 4; unsigned r = ad % u; if (r) p = u - r; return p; }
static inline char* End(B* b) { return (char*)b + fn_801BD324(b) + 4 + fn_801BD370(b); }
// Insert block `blk` into the address-ordered free list h->head, merging with neighbours.
extern "C" B* fn_801BA58C(GP(B)* h, B* blk) {
    unsigned pad1 = Pad(blk);
    blk->hdr = blk->hdr & 0x7ffffff;
    int size = Size(blk->hdr);
    unsigned pad2 = Pad(blk);
    blk->hdr = (blk->hdr & 0xf8000000) | ((size - pad2 + pad1) & 0x7ffffff);
    B* orig = blk;
    B* cur = *h;
    B* prev = 0;
    if (cur && blk > cur) {
        do { prev = cur; cur = cur->next; } while (cur && orig > cur);
    }
    int merged = 0;
    if (prev && !lbl_80405634) lbl_80405634 = 0;
    if (prev) {
        char* e = End(prev);
        if (e == (char*)orig) {
            int n = Size(prev->hdr) + Size(*(U32*)e) + 4;
            prev->hdr = (prev->hdr & 0xf8000000) | (n & 0x7ffffff);
            blk = prev;
            merged = 1;
            prev = prev->prev;
        }
    }
    if (cur) {
        char* e = End(blk);
        if (e == (char*)cur) {
            fn_801BA2A0(h, cur);
            int n = Size(*(U32*)e) + Size(blk->hdr) + 4;
            blk->hdr = (blk->hdr & 0xf8000000) | (n & 0x7ffffff);
        }
    }
    if (!merged) {
        if (!prev) {
            blk->prev = 0;
            blk->next = *h;
            if (*h) (*h)->prev = blk;
            *h = blk;
        } else {
            blk->prev = prev;
            blk->next = prev->next;
            if (prev->next) prev->next->prev = blk;
            prev->next = blk;
        }
    }
    return blk;
}
