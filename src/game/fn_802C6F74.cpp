#include "port/types.h"
#include "game/vtab.h"
struct N { char a[4]; GP(N) next; F32 f8; };
struct O { char a[0x20]; GP(N) v20; };
extern "C" void UiKeyframe__Destroy(N* n, int k);
extern "C" void UiAnimator__RemoveKeysInRange(O* o, float lo, float hi)
{
    N* n = o->v20;
    if (n) {
        do {
            N* nx = n->next;
            if (!(n->f8 < lo) && !(n->f8 > hi)) {
                if (o->v20 == n) o->v20 = nx;
                if (n) UiKeyframe__Destroy(n, 3);
            }
            n = nx;
        } while (n);
    }
}
