// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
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
        unsigned after = b->Pad(); \
        int n = size - after; \
        n = n + pad; \
        b->SetSize(n); \
    }
extern "C" {
int fn_801BD324(Block*); int fn_801BD370(Block*);
void fn_801BA2A0(GP(Block)*, Block*); void fn_801BA550(void*, void*, void*); void fn_801BA518(void*, void*, unsigned);
Block* fn_801BA58C(GP(Block)*, Block*, int, int); Block* fn_801BA574(void*, void*);
}
static inline char* End(Block* b) { return (char*)b + (fn_801BD324(b) + 4) + fn_801BD370(b); }
// Carve an allocation of `need` bytes with alignment `align` from the front of free block b.
extern "C" Block* fn_801BB2FC(GP(Block)* h, Block* b, int need, unsigned align) {
    int size;
    fn_801BA2A0(h, b);
    SET_ALIGN(b, align);
    unsigned gap = b->Pad();
    if (gap > 0x40) {
        char* end = End(b);
        SET_ALIGN(b, 1);
        b->SetSize(gap - 4);
        fn_801BA58C(h, b, 0, 0);
        b = fn_801BA574(End(b), end);
        SET_ALIGN(b, align);
    }
    unsigned rem = b->Size() - need;
    rem &= ~3;
    if (rem > 0x40) {
        b->SetSize(need);
        fn_801BA518(h, End(b), rem);
    }
    return b;
}
