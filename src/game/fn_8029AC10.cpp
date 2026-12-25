#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; char a[0x318]; S32 k; };
extern "C" { extern GP(N) lbl_803D6A18[]; }
extern "C" N* SceneMgr__FindSceneByType(int k)
{
    if (k == 2) return lbl_803D6A18[0];
    N* n = lbl_803D6A18[0];
    if (n) {
        if (n->k == k) return n;
        do {
            n = n->next;
            if (!n) break;
        } while (n->k != k);
    }
    return n;
}
