// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" float lbl_80383AA4[];
#include "math/vec.h"
struct N { GP(N) next; U32 fl; char p[4]; F32 w; char a[0xc]; Vec3f v; };
struct G { char a[0x14]; GP(N) head; char b[0x3c]; GP(S32) cur; char c[0x34]; S32 flag; };
extern "C" {
extern G lbl_803D6224;
void fn_8029DBD0(void* p);
void fn_8029DC20(void* p);
}
extern "C" void fn_8028B2EC(void)
{
    G* g = &lbl_803D6224;
    if (g->flag) return;
    N* n = g->head;
    S32* old = g->cur;
    g->cur = 0;
    float best = lbl_80383AA4[0];
    if (n) {
        G* q = g;
        float zero = best;
        do {
            if ((n->fl & 5) == 5) {
                float d = (n->v * n->v).Ref().Sum();
                if (d > best && n->w > zero) {
                    best = d;
                    q->cur = (S32*)((char*)n + 4);
                }
            }
            n = n->next;
        } while (n);
    }
    g = &lbl_803D6224;
    if (old != g->cur) {
        if (old) fn_8029DBD0(old);
        if (g->cur) fn_8029DC20(g->cur);
    }
}
