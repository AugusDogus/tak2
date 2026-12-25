#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; char a[0x318]; S32 k; };
struct L { GP(N) head; };
extern "C" N* SceneMgr__FindSceneInListByType(L* l, int k)
{
    if (k == 2) return l->head;
    N* n = l->head;
    if (n) {
        if (n->k == k) return n;
        do {
            n = n->next;
            if (!n) break;
        } while (n->k != k);
    }
    return n;
}
