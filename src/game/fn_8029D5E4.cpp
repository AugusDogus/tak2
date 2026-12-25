#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; S32 k; };
struct S { char a[0x10]; GP(N) head; char b[0x10]; S32 on; };
extern "C" { extern S lbl_803D6D1C; }
extern "C" void ShadowMgr__ReplaceInstance(int k, int v)
{
    S* s = &lbl_803D6D1C;
    if (!s->on) return;
    N* n = s->head;
    if (!n) return;
    do {
        if (n->k == k) n->k = v;
        n = n->next;
    } while (n);
}
