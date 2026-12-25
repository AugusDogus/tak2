#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
struct B { U32 hdr; GP(B) next; GP(B) prev; };
extern "C" {
extern S32 lbl_80405634;
unsigned fn_801BD404(B*); unsigned fn_801BD324(B*); int fn_801BD370(B*); void fn_801BA2A0(GP(B)*, B*);
}
// Heap block header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
static inline int Size(B* b) { unsigned h = b->hdr; unsigned s = h & 0x7ffffff; if (h & 0x4000000) s |= 0xf8000000; return s; }
static inline void SetSize(B* b, int n) { b->hdr = (b->hdr & 0xf8000000) | (n & 0x7ffffff); }
// Padding needed to align the payload (block + 4) to the block's alignment unit.
static inline unsigned Pad(B* b) {
    unsigned pad = 0;
    unsigned ad = (unsigned)PORT_ADDR(b) + 4;
    unsigned u = fn_801BD404(b);
    unsigned r = ad % u;
    if (r) pad = u - r;
    return pad;
}
static inline B* End(B* b) { return (B*)((char*)b + (fn_801BD324(b) + 4) + fn_801BD370(b)); }
// Insert block `blk` into the address-ordered free list h->head, merging with neighbours.
extern "C" B* fn_801BA58C(GP(B)* h, B* blk, int, int) {
    int merged = 0;
    B* b;
    do { b = blk; } while (0);   // the do/while(0) blocks are statement macros of the original
    unsigned pad = Pad(b);
    b->hdr = b->hdr & 0x7ffffff;
    int size = Size(b);
    unsigned pad2 = Pad(b);
    do { SetSize(b, size - pad2 + pad); } while (0);
    B* cur = *h;
    B* prev = 0;
    while (cur && blk > cur) {
        prev = cur;
        cur = cur->next;
    }
    merged = 0;
    do {
        if (prev) {
            do { if (!lbl_80405634) lbl_80405634 = 0; } while (0);
        }
    } while (0);
    B* after = 0;   // unused, but its test decides where cur is compared
    if (cur) after = cur->next;
    do {
        B* p = prev;
        if (p) {
            B* next = End(p);
            if (next == blk) {
                SetSize(p, Size(p) + Size(next) + 4);
                b = p;
                merged = 1;
                prev = p->prev;
            }
        }
    } while (0);
    if (cur) {
        B* next = End(b);
        if (next == cur) {
            fn_801BA2A0(h, cur);
            SetSize(b, Size(next) + Size(b) + 4);
        }
    }
    if (!merged) {
        if (!prev) {
            b->next = *h;
            b->prev = 0;
            if (*h) (*h)->prev = b;
            *h = b;
        } else {
            b->prev = prev;
            b->next = prev->next;
            if (prev->next) prev->next->prev = b;
            prev->next = b;
        }
    }
    return b;
}
