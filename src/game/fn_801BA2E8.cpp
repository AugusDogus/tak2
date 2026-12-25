#include "port/types.h"
struct N { S32 a; GP(N) next; };
extern "C" N* MemHeap__FindFreeBlock(GP(N)* head, N* x) {
    N* p = *head;
    if (p == 0 || p == x) return p;
    for (;;) {
        p = p->next;
        if (p == 0 || p == x) return p;
    }
}
