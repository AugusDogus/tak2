#include "port/types.h"
struct H { char pad[8]; GP(H) next; S32 pad2; U32 base; U32 size; };
extern "C" H* fn_801BA238(H* h, unsigned addr) {
    for (; h; h = h->next) {
        if (addr >= h->base && addr < h->base + h->size) return h;
    }
    return 0;
}
