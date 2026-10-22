#include "port/types.h"
struct N { S32 a; GP(N) next; };
extern "C" N* fn_801BA2E8(GP(N)* head, N* x) {
    N* p = *head;
    if (p == 0 || p == x) return p;
    for (;;) {
        p = p->next;
        if (p == 0 || p == x) return p;
    }
}
