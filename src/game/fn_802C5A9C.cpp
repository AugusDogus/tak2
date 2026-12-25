#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x98]; GP(N) next; };
struct L { GP(N) head; };
extern "C" {
void DebugWindow__Show(N* n);
void fn_802C6250(N* n, int a);
}
extern "C" void DebugWindowGroup__SetVisible(L* l, int on)
{
    if (!l) return;
    N* n = l->head;
    if (!n) return;
    do {
        if (on) DebugWindow__Show(n);
        else fn_802C6250(n, 1);
        n = n->next;
    } while (n);
}
