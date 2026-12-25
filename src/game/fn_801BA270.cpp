#include "port/types.h"
struct H { char pad[8]; GP(H) next; };
extern "C" H* gMemPoolList;
extern "C" int MemHeap__IsRegistered(H* h) {
    for (H* p = gMemPoolList; p; p = p->next) {
        if (h == p) return 1;
    }
    return 0;
}
