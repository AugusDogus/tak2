#include "port/types.h"
#include "game/vtab.h"
struct G { char a[0x20]; S32 p20; S32 p24; };
extern "C" {
extern S32 lbl_803D6C3C[];
extern GP(G) gGfxContext;
void fn_802B23A0(int a);
void fn_802BA2C4(int a);
void MatrixStack__LoadIdentity(void);
}
extern "C" void fn_8029939C(void)
{
    int z = 0;
    lbl_803D6C3C[0] = z;
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__LoadIdentity();
    G* g = gGfxContext;
    g->p20 = z;
    g->p24 = z;
}
