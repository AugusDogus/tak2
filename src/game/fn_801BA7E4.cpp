#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801BA238=0 PPC_FEWVALS=2
extern "C" {
extern S32 lbl_80405F34;
unsigned fn_801BD3EC(void*); int fn_801BD324(void*); int fn_801BD370(void*);
void* fn_801BA238(int, void*); void fn_801BA550(void*, void*, void*);
}
static inline int Size(unsigned h) { unsigned s = h & 0x7ffffff; if (h & 0x4000000) s |= 0xf8000000; return s; }
static inline char* Ceil(char* p, unsigned mask) { while ((unsigned)p & mask) p += 4; return p; }
static inline char* End(U32* b) { return (char*)b + fn_801BD324(b) + 4 + fn_801BD370(b); }
// Shrink block b by `cut` bytes (kept to a minimum size of 0x3c), returning the tail to the heap.
extern "C" char* fn_801BA7E4(U32* b, unsigned cut) {
    if (cut & 3) cut = cut - (cut & 3);
    int ns = Size(*b) - cut;
    if (ns <= 0x3b) { cut = cut - 0x3c + ns; ns = 0x3c; }
    if (cut > 0x3f) {
        void* h = fn_801BA238(lbl_80405F34, b);
        if (!h) return Ceil((char*)b + 4, fn_801BD3EC(b));
        char* oldEnd = End(b);
        *b = (*b & 0xf8000000) | (ns & 0x7ffffff);
        fn_801BA550(h, End(b), oldEnd);
    }
    return Ceil((char*)b + 4, fn_801BD3EC(b));
}
