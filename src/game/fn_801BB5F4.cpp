#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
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
#define REALIGN(b, align) do { \
    unsigned pad1_ = Pad(b); \
    *(b) = (*(b) & 0x7ffffff) | (Log2(align) << 27); \
    int size_ = Size(*(b)); \
    unsigned pad2_ = Pad(b); \
    SetSize((b), size_ - pad2_ + pad1_); \
} while (0)
// Carve an allocation of `need` bytes with alignment `align` from the back of free block b.
extern "C" U32* fn_801BB5F4(void* h, U32* b, int need, unsigned align) {
    fn_801BA2A0(h, b);
    int rem = Size(*b) - need;
    char* end = End(b);
    unsigned gap = 0;
    unsigned mod = (unsigned)(end - need) % align;
    if (mod) gap = mod;
    rem = (rem - gap) & ~3;
    if ((unsigned)rem > 0x40) {
        SetSize(b, rem - 4);
        fn_801BA58C(h, b, 0, 0);
        if (gap > 0x40) {
            char* start = end - gap;
            fn_801BA550(h, start, end);
            end = start;
        }
        U32* nb = (U32*)fn_801BA574(End(b), end);
        REALIGN(nb, align);
        b = nb;
    } else {
        REALIGN(b, align);
    }
    return b;
}
