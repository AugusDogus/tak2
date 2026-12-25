#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803831D4[];
int dblFindSection(int a, char* b, int c, int d);
void fn_8029F2C0(int r);
}
extern "C" void EffectHandle__ForgetTextureSetByName(int v)
{
    int r = dblFindSection(0x82, lbl_803831D4, v, 0);
    if (!r) r = dblFindSection(0x86, lbl_803831D4, v, 0);
    fn_8029F2C0(r);
}
