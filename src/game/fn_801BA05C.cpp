#include "port/types.h"
struct N { U32 hdr; GP(N) next; };
extern "C" int fn_801BA270(void*);
extern "C" int fn_801BA05C(GP(N)* h) {
    if (!fn_801BA270(h)) return 0;
    N* n = *h;
    int sum = 0;
    while (n) {
        unsigned v = n->hdr;
        unsigned sz = v & 0x7ffffff;
        if (v & 0x4000000) sz |= 0xf8000000;
        n = n->next;
        sum += sz;
    }
    return sum;
}
