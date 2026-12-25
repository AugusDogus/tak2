#include "port/types.h"
// Heap block header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
#define GET_SIZE(s, b) s = (b)->hdr & 0x7ffffff; if ((b)->hdr & 0x4000000) s |= 0xf8000000
#ifdef TAK2_HOST
#define BIT(e) (((e) & 32) ? 0 : (int)(1u << ((e) & 31)))   // PowerPC slw: shifts of 32..63 give 0, which ends Log2(0)
#else
#define BIT(e) (1 << (e))
#endif
struct Block { U32 hdr; };
extern "C" { unsigned fn_801BD3EC(Block*); unsigned fn_801BD404(Block*); }
static inline void SetSize(Block* b, int n) { b->hdr = (b->hdr & 0xf8000000) | (n & 0x7ffffff); }
static inline unsigned Log2(int a) { unsigned e = 0; while (a != BIT(e)) e++; return e; }
static inline void SetAlign(Block* b, int a) { b->hdr = (b->hdr & 0x7ffffff) | (Log2(a) << 27); }
// Address of the first aligned word behind the header.
static inline unsigned Data(Block* b) {
    unsigned mask = fn_801BD3EC(b);
    unsigned p = (unsigned)PORT_ADDR(b) + 4;
    while (p & mask) p += 4;
    return p;
}
// Padding needed to align the payload (block + 4) to the block's alignment unit.
static inline unsigned Pad(Block* b) {
    unsigned pad = 0;
    unsigned u = fn_801BD404(b);
    unsigned ad = (unsigned)PORT_ADDR(b) + 4;
    unsigned r = ad % u;
    if (r) pad = u - r;
    return pad;
}
// Re-align block b to `align` and report whether its first payload address stayed the same.
// The old alignment is restored.
extern "C" int fn_801BA334(Block* b, int align) {
    int size;       // both shared by the two passes
    unsigned pad;
    int old = 1 << (b->hdr >> 27);
    unsigned p0 = Data(b);
    pad = Pad(b);
    SetAlign(b, align);
    GET_SIZE(size, b);
    unsigned pad2 = Pad(b);
    SetSize(b, size - pad2 + pad);
    int same = Data(b) == p0;
    pad = Pad(b);
    SetAlign(b, old);
    GET_SIZE(size, b);
    unsigned pad3 = Pad(b);
    SetSize(b, size - pad3 + pad);
    return same;
}
