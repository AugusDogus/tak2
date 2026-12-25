#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// Heap block header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
struct Block;
extern "C" unsigned fn_801BD404(Block*);   // alignment unit
#define GET_SIZE(s) s = hdr & 0x7ffffff; if (hdr & 0x4000000) s |= 0xf8000000
struct Block {
    U32 hdr;
    GP(Block) next;
    GP(Block) prev;
    int Size() const
    {
        int s;
        GET_SIZE(s);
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
    // Change the alignment, keeping the end of the block in place.
    // The first and last size reads are unused and leave no code, but they decide the schedule.
    void SetAlign(unsigned a)
    {
        int size;
        GET_SIZE(size);
        unsigned pad = Pad();
        hdr = (hdr & 0x7ffffff) | (Log2(a) << 27);
        GET_SIZE(size);
        SetSize(size - Pad() + pad);
        GET_SIZE(size);
    }
};
struct Heap;
extern "C" {
int fn_801BD324(Block*); int fn_801BD370(Block*);
void fn_801BA2A0(Heap*, Block*); void fn_801BA550(Heap*, void*, void*);
int fn_801BA58C(Heap*, Block*, int, int); Block* fn_801BA574(void*, void*);
}
static inline char* End(Block* b) { return (char*)b + (fn_801BD324(b) + 4) + fn_801BD370(b); }
// Carve an allocation of `need` bytes with alignment `align` from the back of free block b.
extern "C" Block* fn_801BB5F4(Heap* h, Block* b, int need, unsigned align) {
    fn_801BA2A0(h, b);
    unsigned rem = b->Size() - need;
    char* end = End(b);
    char* start = end;
    unsigned gap = 0;
    unsigned mod = (unsigned)(end - need) % align;
    if (mod) gap = mod;
    rem -= gap;
    rem &= ~3;
    if (rem > 0x40) {
        rem -= 4;
        b->SetSize(rem);
        fn_801BA58C(h, b, 0, 0);
        if (gap > 0x40) {
            start -= gap;
            fn_801BA550(h, start, end);
        }
        Block* nb = fn_801BA574(End(b), start);
        nb->SetAlign(align);
        b = nb;
    } else {
        b->SetAlign(align);
    }
    return b;
}
