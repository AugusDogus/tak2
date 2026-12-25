#include "port/types.h"
struct N { S32 a; GP(N) next; };
extern "C" { int fn_801BA05C(N*); int fn_801B9E78(N*); }
extern "C" int MemHeap__GetStats(GP(N)* h, S32* b, S32* c, S32* d, S32* e) {
    int n = 0;
    for (N* p = *h; p; p = p->next) n++;
    *c = n;
    *b = fn_801BA05C((N*)h);
    *e = 0;
    *d = fn_801B9E78((N*)h) - *b;
}
