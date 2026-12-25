#include "port/types.h"
extern "C" { char* fn_801B9D98(void*); void MemHeap__PrintBlock(int, void*, const char*, const char*, ...); }
struct B { S32 a; GP(B) next; GP(B) prev; };
extern "C" void fn_801BB860(GP(B)* h) {
    for (B* b = *h; b; b = b->next) {
        char* p = fn_801B9D98(b->prev);
        char* n = fn_801B9D98(b->next);
        MemHeap__PrintBlock(6, b, "\x1b[32m", "FreeBlock (p:%s, n:%s)", p, n);
    }
}
