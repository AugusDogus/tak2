#include "port/types.h"
struct H { char pad[8]; GP(H) next; S32 pad2; U32 base; U32 size; };
extern "C" H* MemHeap__FindRegion(H* h, unsigned addr) {
    for (; h; h = h->next) {
        if (addr >= h->base && addr < h->base + h->size) return h;
    }
    return 0;
}
