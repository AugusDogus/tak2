#include "port/types.h"
struct G { char pad[0x40]; GP(S32) p40; S32 c44; S32 a48[5]; S32 b5c[5]; };
extern "C" { extern G lbl_803D6A08; }
extern "C" void fn_8029A754(void)
{
    lbl_803D6A08.c44 = 0;
    G* g = &lbl_803D6A08;
    for (int i = 0; i < 5; i++) {
        g->a48[i] = (int)(g->p40 + g->c44);
        g->c44 += g->b5c[i];
    }
}
