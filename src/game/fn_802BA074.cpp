#include "port/types.h"
struct GfxGlobals { S32 fbWidth; S32 xfbHeight; char pad[0x4c]; };
extern "C" {
extern GfxGlobals lbl_803A9380;
void fn_802BA0AC(int, int, int, int);    // viewport + scissor
}
// Full-screen viewport and scissor.
extern "C" void fn_802BA074(void)
{
    fn_802BA0AC(0, 0, lbl_803A9380.fbWidth, lbl_803A9380.xfbHeight);
}
