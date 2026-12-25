// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801BA238=0 PPC_FEWVALS=2
#include "port/types.h"
struct Heap;
extern "C" {
extern GP(Heap) lbl_80405F34;
unsigned fn_801BD3EC(U32*); unsigned fn_801BD324(U32*); int fn_801BD370(U32*);
Heap* fn_801BA238(Heap*, void*); void fn_801BA550(Heap*, void*, void*);
}
static inline int IsNull(void* p) { return p == 0; }
// Heap block header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
static inline int Size(U32* b) { unsigned h = *b; unsigned s = h & 0x7ffffff; if (h & 0x4000000) s |= 0xf8000000; return s; }
static inline void SetSize(U32* b, int n) { *b = (*b & 0xf8000000) | (n & 0x7ffffff); }
static inline char* Data(U32* b) {
    unsigned mask = fn_801BD3EC(b);
    char* p = (char*)b + 4;
    while ((unsigned)PORT_ADDR(p) & mask) p += 4;
    return p;
}
static inline char* End(U32* b) { return (char*)b + (fn_801BD324(b) + 4) + fn_801BD370(b); }
// Shrink block b by `cut` bytes (kept to a minimum size of 0x3c), returning the tail to the heap.
extern "C" char* fn_801BA7E4(U32* b, unsigned cut) {
    if (cut & 3) cut -= cut & 3;
    int size = Size(b) - cut;
    if (size < 0x3c) {
        cut -= 0x3c - size;
        size = 0x3c;
    }
    if (cut > 0x3f) {
        Heap* h = fn_801BA238(lbl_80405F34, b);
        if (IsNull(h)) return Data(b);
        char* oldEnd = End(b);
        SetSize(b, size);
        size = Size(b);   // unused, but it decides the register allocation
        fn_801BA550(h, End(b), oldEnd);
    }
    return Data(b);
}
