#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0
struct G { char pad[0x2c]; GP(U16) k[10]; char pad2[0x54 - 0x54]; S32 cap[10]; S32 cnt[10]; };
struct G2 { char pad[0x2c]; GP(U16) k[10]; S32 cap[10]; S32 cnt[10]; };
struct O {
    char pad[0xc];
    GP(void) p0c;
    S32 i10;
    char pad2[0x38 - 0x14];
    S32 i38;
    GP(S32) p3c;
    GP(char) p40;
    GP(char) p44;
};
extern "C" {
extern G2 lbl_803D7078;
extern F32 lbl_80384054[];
void* fn_801BA0CC(int, int);
int fn_802A0EB0(void*, int, char*, char*, float);
}
extern "C" void fn_802A1BE4(O* o, U16* k) {
    int i = 0;
    G2* g = &lbl_803D7078;
    if (g->k[0] != k) {
        do {
            i++;
            if (i > 9) break;
        } while (g->k[i] != k);
    }
    if (i == 10) {
        o->i10 = -1;
    } else {
        o->i10 = i;
        int c = g->cnt[i];
        if (c >= g->cap[i]) return;
        g->cnt[i] = c + 1;
    }
    o->p3c = (S32*)fn_801BA0CC(o->i38 * 4, 8);
    o->p40 = (char*)fn_801BA0CC(o->i38 * 0xc, 8);
    o->p44 = (char*)fn_801BA0CC(o->i38 * 0xc, 8);
    int j = 0;
    if (j < o->i38) {
        int off = 0;
        int p = 0;
        do {
            o->p3c[j] = fn_802A0EB0(o->p0c, *k, o->p40 + p, o->p44 + p, lbl_80384054[0]);
            j++;
            p += 0xc;
        } while (j < o->i38);
    }
}
