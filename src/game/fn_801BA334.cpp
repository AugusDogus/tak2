#include "port/types.h"
extern "C" { unsigned fn_801BD3EC(void*); unsigned fn_801BD404(void*); }
// Header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
static inline int Size(unsigned h) { unsigned s = h & 0x7ffffff; if (h & 0x4000000) s |= 0xf8000000; return s; }
static inline unsigned Ceil(unsigned p, unsigned mask) { while (p & mask) p += 4; return p; }
static inline unsigned Pad(U32* b) { unsigned p = 0; unsigned u = fn_801BD404(b); unsigned ad = (unsigned)b + 4; unsigned r = ad % u; if (r) p = u - r; return p; }
static inline unsigned Log2(unsigned a) { unsigned e = 0; if (a != 1) { do { e++; } while (a != ((e & 32) ? 0u : 1u << (e & 31)));   /* slw: shifts of 32..63 give 0 (align 0 ends at e = 32 on the console; a plain << loops forever on the host) */ } return e; }
// Re-align block b to `align` and report whether its first payload address stayed the same.
extern "C" int fn_801BA334(U32* b, unsigned align) {
    unsigned old = 1u << (*b >> 27);
    unsigned p0 = Ceil((unsigned)b + 4, fn_801BD3EC(b));
    unsigned addr = (unsigned)b + 4;
    unsigned pad1 = Pad(b);
    *b = (*b & 0x7ffffff) | (Log2(align) << 27);
    int size = Size(*b);
    unsigned pad2 = Pad(b);
    *b = (*b & 0xf8000000) | ((size - pad2 + pad1) & 0x7ffffff);
    unsigned p1 = Ceil(addr, fn_801BD3EC(b));
    int same = p1 == p0;
    pad1 = Pad(b);
    *b = (*b & 0x7ffffff) | (Log2(old) << 27);
    size = Size(*b);
    pad2 = Pad(b);
    *b = (*b & 0xf8000000) | ((size - pad2 + pad1) & 0x7ffffff);
    return same;
}
