#include "port/types.h"
struct G { char pad[0x28]; S32 i28; S32 i2c; char pad2[0x20]; S32 arr[40]; };
extern "C" {
extern G lbl_803D6F84;
extern S32 lbl_803D7074[];
void fn_8029FAA4(void);
void fn_8029FEA0(void);
}
extern "C" void fn_8029EAF0(void)
{
    fn_8029FAA4();
    G* g = &lbl_803D6F84;
    g->i2c = 0;
    g->i28 = 0;
    fn_8029FEA0();
    for (int i = 39; i >= 0; i--) g->arr[i] = 0;
    lbl_803D7074[0] = 0;
}
