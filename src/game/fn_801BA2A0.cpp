#include "port/types.h"
struct N { S32 a; GP(N) next; GP(N) prev; };
extern "C" void fn_801BA2A0(GP(N)* head, N* n) {
    if (n->prev) n->prev->next = n->next;
    else *head = n->next;
    if (n->next) {
        n->next->prev = n->prev;
        n->next = 0;
    }
    n->prev = 0;
}
