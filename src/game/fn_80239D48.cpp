#include "port/types.h"
#include "game/vtab.h"
struct N; struct NB { GP(N) first; char d[0x30]; VS6(f0) virtual void s6(); };
struct N : NB { char pad[0x17c - 0x38]; GP(N) next; char p180[8]; S32 f188; };
struct L { GP(N) head; };
extern "C" void BoneChainSet__DeactivateAll(L* l) {
    N* n = l->head;
    while (n) {
        n->f188 = 0;
        if (n->first) n = n->first; else n = n->next;
    }
    n = l->head;
    while (n) { n->s6(); n = n->next; }
}
