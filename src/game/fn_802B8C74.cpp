#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[4]; U16 h4; U16 h6; U16 h8; U16 ha; U16 hc; U16 he; U16 h10; U16 h12; S32 v14; };
struct S { char a[0xa0]; GP(Ent) t[3]; S32 n[3]; };
extern "C" { extern S lbl_803DAE68; }
extern "C" unsigned TextureMgr__AllocRenderTarget(int i)
{
    S* s = &lbl_803DAE68;
    if (!s->t[i]) return 0;
    int n = s->n[i];
    int k = 0;
    Ent* e = s->t[i];
    if (k < n) {
        do {
            if (e->v14) {
                e->v14 = 0;
                return k | 0x8000;
            }
            k++;
            e++;
        } while (k < n);
    }
    return 0;
}
