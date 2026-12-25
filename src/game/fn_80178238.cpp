// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
struct Key { S32 id; S32 state; };
struct Combo { char pad[0x14]; S32 kind; S32 n18; Key keys[8]; char p5c[0x10]; F32 time; GP(Combo) next; };
struct List { char pad[0x24]; GP(Combo) head; };
// Reset a combo's timer and push it on the list; the second loop only counts the keys left from the first usable one.
extern "C" void fn_80178238(List* p, Combo* q) {
    q->time = 1.0f;
    if (q->kind == 0) {
        int first = -1;
        int i;
        for (i = 0; i <= 7; i++) {
            Key* k = &q->keys[i];
            if (k->state == 1 || k->state == 3 || (k->state == 0 && k->id != 0x14)) {
                first = i;
                break;
            }
        }
        if (first != -1)
            for (i = first; i <= 7; i++) {
            }
    }
    q->next = p->head;
    p->head = q;
}
