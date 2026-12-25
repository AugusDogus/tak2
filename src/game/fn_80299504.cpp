#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802B1D44(int a);
void RenderState__SetDefaults(void);
}
extern "C" void fn_80299504(void)
{
    fn_802B1D44(3);
    fn_802B1D44(0x19);
    fn_802B1D44(0x17);
    fn_802B1D44(0x16);
    fn_802B1D44(5);
    fn_802B1D44(6);
    fn_802B1D44(4);
    RenderState__SetDefaults();
}
