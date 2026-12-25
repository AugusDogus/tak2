#include "port/types.h"
extern "C" {
extern F32 lbl_803845AC[];             // 1.0
extern F32 lbl_803845B0[];             // 0.0
extern char lbl_803D6BE0[];              // fog/config record
void RenderState__Change(int, int);              // set render state entry
int fn_802B1F64(float);                  // float as state value
void TextureStageState__ResetAll(void);                  // reset channels
void VertexStream__Disable(int);
void fn_802B8E64(int);
}
// Default render state.
extern "C" void RenderState__SetDefaults(void)
{
    RenderState__Change(0x16, -1);
    RenderState__Change(2, 1);
    RenderState__Change(3, 1);
    RenderState__Change(9, 1);
    RenderState__Change(0xf, 0);
    RenderState__Change(0x10, 1);
    RenderState__Change(0x19, fn_802B1F64(lbl_803845AC[0]));
    RenderState__Change(0x1a, fn_802B1F64(lbl_803845AC[0]));
    RenderState__Change(0x1e, fn_802B1F64(lbl_803845AC[0]));
    RenderState__Change(0x17, 0);
    RenderState__Change(6, 1);
    RenderState__Change(7, fn_802B1F64(lbl_803845B0[0]));
    RenderState__Change(8, fn_802B1F64(lbl_803845AC[0]));
    RenderState__Change(0, 2);
    RenderState__Change(1, 1);
    RenderState__Change(4, 5);
    RenderState__Change(5, 1);
    RenderState__Change(0x1b, 0);
    RenderState__Change(0x1c, 0);
    char* c = lbl_803D6BE0;
    if (*(S32*)(c + 0x3c)) {
        RenderState__Change(0x12, 6);
        RenderState__Change(0x13, *(unsigned char*)(c + 0x40));
        RenderState__Change(0x11, 1);
    } else {
        RenderState__Change(0x12, 6);
        RenderState__Change(0x13, 0);
        RenderState__Change(0x11, 1);
    }
    RenderState__Change(0x14, fn_802B1F64(lbl_803845AC[0]));
    TextureStageState__ResetAll();
    VertexStream__Disable(0);
    VertexStream__Disable(2);
    VertexStream__Disable(1);
    fn_802B8E64(1);
    VertexStream__Disable(3);
    fn_802B8E64(0);
    VertexStream__Disable(3);
}
