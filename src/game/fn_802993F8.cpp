#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80383D38[];
extern S32 lbl_803D6C30[];
void RenderState__Change(int a, int b);
int fn_802B1F64(float f);
int fn_802B1C0C(int a);
void fn_802B1D28(int a);
void TextureStageState__ResetAll(void);
void VertexStream__Enable(int a);
void VertexStream__Disable(int a);
void fn_802B8E64(int a);
}
extern "C" void ProjectedTexture__BeginPass(int v)
{
    RenderState__Change(3, v);
    RenderState__Change(0x19, fn_802B1F64(lbl_80383D38[0]));
    RenderState__Change(0x17, 0);
    fn_802B1C0C(0x16);
    RenderState__Change(0x16, -1);
    if (lbl_803D6C30[0]) RenderState__Change(0x16, 0xff8080ff);
    RenderState__Change(5, 1);
    RenderState__Change(6, 0);
    fn_802B1D28(3);
    fn_802B1D28(0x19);
    fn_802B1D28(0x17);
    fn_802B1D28(0x16);
    fn_802B1D28(5);
    fn_802B1D28(6);
    fn_802B1D28(4);
    TextureStageState__ResetAll();
    VertexStream__Enable(0);
    VertexStream__Disable(2);
    VertexStream__Disable(1);
    fn_802B8E64(1);
    VertexStream__Disable(3);
    fn_802B8E64(0);
    VertexStream__Enable(3);
}
