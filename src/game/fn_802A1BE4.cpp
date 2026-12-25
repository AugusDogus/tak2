#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0
struct V { F32 x, y, z; };
struct Mgr { char pad[0x2c]; S32 key[10]; S32 cap[10]; S32 cnt[10]; };
struct O {
    char pad[0xc]; GP(void) p0c; S32 i10; char pad2[0x24]; S32 n; GP(S32) h; GP(V) a; GP(V) b;
};
extern "C" {
extern Mgr lbl_803D7078;
void* fn_801BA0CC(int, int);
int fn_802A0EB0(void*, int, V*, V*, float);
}
#define G lbl_803D7078
extern "C" void fn_802A1BE4(O* o, U16* k)
{
    int i;
    for (i = 0; i < 10; i++) if ((int)k == G.key[i]) break;
    if (i == 10) {
        o->i10 = -1;
    } else {
        o->i10 = i;
        if (G.cnt[i] >= G.cap[i]) return;
        G.cnt[i]++;
    }
    o->h = (S32*)fn_801BA0CC(o->n * 4, 8);
    o->a = (V*)fn_801BA0CC(o->n * 12, 8);
    o->b = (V*)fn_801BA0CC(o->n * 12, 8);
    for (i = 0; i < o->n; i++)
        o->h[i] = fn_802A0EB0(o->p0c, *k, &o->a[i], &o->b[i], 1.0f);
}
