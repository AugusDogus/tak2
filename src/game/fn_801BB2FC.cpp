#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" {
unsigned fn_801BD404(void*); int fn_801BD324(void*); int fn_801BD370(void*);
void fn_801BA2A0(void*, void*); void fn_801BA550(void*, void*, void*); void fn_801BA518(void*, void*, unsigned);
void fn_801BA58C(void*, void*, int, int); void* fn_801BA574(void*, void*);
}
static inline int Size(unsigned h) { unsigned s = h & 0x7ffffff; if (h & 0x4000000) s |= 0xf8000000; return s; }
static inline unsigned Pad(void* bp) { unsigned p = 0; unsigned u = fn_801BD404(bp); unsigned ad = (unsigned)bp + 4; unsigned r = ad % u; if (r) p = u - r; return p; }
static inline unsigned Log2(unsigned a) { unsigned e = 0; if (a != 1) { do { e++; } while (a != ((e & 32) ? 0u : 1u << (e & 31)));   /* slw: shifts of 32..63 give 0 (align 0 ends at e = 32 on the console; a plain << loops forever on the host) */ } return e; }
static inline char* End(void* b) { return (char*)b + fn_801BD324(b) + 4 + fn_801BD370(b); }
static inline void SetSize(U32* b, int n) { *b = (*b & 0xf8000000) | (n & 0x7ffffff); }
// Give block b alignment exponent log2(align), adjusting its size by the padding change.
static inline void Realign(U32* b, unsigned align) {
    unsigned addr = (unsigned)b + 4;
    unsigned pad1 = Pad(b);
    *b = (*b & 0x7ffffff) | (Log2(align) << 27);
    int size = Size(*b);
    unsigned pad2 = Pad(b);
    SetSize(b, size - pad2 + pad1);
}
// Carve an allocation of `need` bytes with alignment `align` from the front of free block b.
extern "C" U32* fn_801BB2FC(void* h, U32* b, int need, unsigned align) {
    fn_801BA2A0(h, b);
    Realign(b, align);
    unsigned gap = Pad(b);
    if (gap > 0x40) {
        char* oldEnd = End(b);
        unsigned da = Pad(b);
        asm volatile ("" : : "r" (da));
        *b = *b & 0x7ffffff;
        int ds = Size(*b);
        asm volatile ("" : : "r" (ds));
        unsigned db = Pad(b);
        asm volatile ("" : : "r" (db));
        SetSize(b, gap - 4);
        fn_801BA58C(h, b, 0, 0);
        b = (U32*)fn_801BA574(End(b), oldEnd);
        Realign(b, align);
    }
    int rem = (Size(*b) - need) & ~3;
    if ((unsigned)rem > 0x40) {
        *b = (*b & 0xf8000000) | (need & 0x7ffffff);
        fn_801BA518(h, End(b), rem);
    }
    return b;
}
