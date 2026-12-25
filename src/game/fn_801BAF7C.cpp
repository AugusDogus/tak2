#include "port/types.h"
// Heap block header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
struct Block;
extern "C" unsigned fn_801BD404(Block*);   // alignment unit
#define GET_SIZE(s, b) s = (b)->hdr & 0x7ffffff; if ((b)->hdr & 0x4000000) s |= 0xf8000000
struct Block {
    U32 hdr;
    GP(Block) next;
    GP(Block) prev;
    int Size() const
    {
        int s;
        GET_SIZE(s, this);
        return s;
    }
    void SetSize(int n) { hdr = (hdr & 0xf8000000) | (n & 0x7ffffff); }
    // Padding needed to align the payload to the block's alignment unit.
    unsigned Pad()
    {
        unsigned pad = 0;
        unsigned u = fn_801BD404(this);
        unsigned ad = (unsigned)PORT_ADDR(this) + 4;
        unsigned r = ad % u;
        if (r) pad = u - r;
        return pad;
    }
    static unsigned Log2(unsigned a)
    {
        unsigned e = 0;
#ifdef TAK2_HOST
        while (a != ((e & 32) ? 0u : 1u << (e & 31))) e++;   // slw: shifts of 32..63 give 0
#else
        while (a != 1u << e) e++;
#endif
        return e;
    }
};
// Change the alignment, keeping the end of the block in place.
#define SET_ALIGN(b, a) { \
        unsigned pad = b->Pad(); \
        b->hdr = (b->hdr & 0x7ffffff) | (Block::Log2(a) << 27); \
        GET_SIZE(size, b); \
        b->SetSize(size - b->Pad() + pad); \
    }
extern "C" S32 lbl_80405634;
#define CHECK_MODE() do { if (!lbl_80405634) lbl_80405634 = 0; } while (0)
// Best fit: smallest free block holding more than `req` bytes when aligned to `align`.
extern "C" Block* fn_801BAF7C(GP(Block)* h, int req, unsigned align) {
    Block* best = 0;
    CHECK_MODE();
    int bestSize = 0x7fffffff;
    Block* b = *h;
    CHECK_MODE();
    for (; b; b = b->next) {
        int size;
        SET_ALIGN(b, align);
        int cand = b->Size();
        SET_ALIGN(b, 1);
        if (cand > req && cand < bestSize) {
            bestSize = cand;
            best = b;
        }
    }
    return best;
}
