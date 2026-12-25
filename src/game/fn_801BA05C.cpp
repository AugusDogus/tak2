#include "port/types.h"
// Heap block header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
#define GET_SIZE(s, b) s = (b)->hdr & 0x7ffffff; if ((b)->hdr & 0x4000000) s |= 0xf8000000
struct Block { U32 hdr; GP(Block) next; };
struct Heap { GP(Block) free; };
extern "C" int MemHeap__IsRegistered(Heap*);
// Total payload of the free blocks of heap h, 0 if h is not a registered heap.
extern "C" int fn_801BA05C(Heap* h) {
    int size;
    if (!MemHeap__IsRegistered(h)) return 0;
    Block* b = h->free;
    int sum = 0;
    while (b) {
        GET_SIZE(size, b);
        sum += size;
        b = b->next;
        if ((unsigned)sum + size + 4 > (unsigned)sum) size = 0;   // size is not read again, but the test decides the registers (as in MemFree)
    }
    return sum;
}
