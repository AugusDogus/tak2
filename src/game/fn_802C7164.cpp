#include "port/types.h"
#include "game/vtab.h"
struct N { char a[4]; GP(N) v4; F32 f8; char b[8]; };
struct O { char a[0x14]; GP(N) v14; GP(N) v18; char c[4]; GP(N) v20; };
extern "C" { extern F32 lbl_80384FA8[]; }
extern "C" float UiAnimator__GetEndTime(O* o)
{
    N* n = o->v18;
    if (!n) {
        n = o->v14;
        if (!n) {
            n = o->v20;
            if (!n) return lbl_80384FA8[0];
        }
    }
    while (n->v4) n = n->v4;
    return n->f8;
}
