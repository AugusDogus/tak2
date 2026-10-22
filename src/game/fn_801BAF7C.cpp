#include "port/types.h"
extern "C" unsigned fn_801BD404(void*);
struct B { U32 hdr; GP(B) next; };
static inline int Size(unsigned h) { unsigned s = h & 0x7ffffff; if (h & 0x4000000) s |= 0xf8000000; return s; }
static inline unsigned Pad(B* b) { unsigned p = 0; unsigned u = fn_801BD404(b); unsigned ad = (unsigned)b + 4; unsigned r = ad % u; if (r) p = u - r; return p; }
static inline unsigned Log2(unsigned a) { unsigned e = 0; if (a != 1) { do { e++; } while (a != ((e & 32) ? 0u : 1u << (e & 31)));   /* slw: shifts of 32..63 give 0 (align 0 ends at e = 32 on the console; a plain << loops forever on the host) */ } return e; }
// Best fit: smallest free block holding more than `req` bytes when aligned to `align`.
extern "C" int lbl_80405634;
extern "C" B* fn_801BAF7C(GP(B)* h, int req, unsigned align) {
    B* best = 0;
    if (!lbl_80405634) lbl_80405634 = 0;
    int bestSize = 0x7fffffff;
    B* b = *h;
    if (!lbl_80405634) lbl_80405634 = 0;
    for (; b; b = b->next) {
        unsigned pad1 = Pad(b);
        b->hdr = (b->hdr & 0x7ffffff) | (Log2(align) << 27);
        int size = Size(b->hdr);
        unsigned pad2 = Pad(b);
        b->hdr = (b->hdr & 0xf8000000) | ((size - pad2 + pad1) & 0x7ffffff);
        int cand = Size(b->hdr);
        pad1 = Pad(b);
        b->hdr = b->hdr & 0x7ffffff;
        size = Size(b->hdr);
        pad2 = Pad(b);
        b->hdr = (b->hdr & 0xf8000000) | ((size - pad2 + pad1) & 0x7ffffff);
        if (cand > req && cand < bestSize) { bestSize = cand; best = b; }
    }
    return best;
}
