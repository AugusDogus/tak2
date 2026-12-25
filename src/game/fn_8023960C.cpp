#include "port/types.h"
struct G { char pad[0x3c]; S32 p3c, p40; };
extern "C" {
extern F32 lbl_80380144[];
extern F32 lbl_80380148[];
extern F32 lbl_8038014C[];
extern GP(G) gGfxContext;
extern char lbl_803D570C[];
extern char lbl_803D573C[];
void fn_802BA2C4(int);
void MatrixStack__Push(void);
void MatrixStack__LoadIdentity(void);
void MatrixStack__Ortho(float, float, float, float, float, float);
void fn_802B23A0(int);
void RenderState__Change(int, int);
int Gfx__PackColor(unsigned char*);
void TextureStageState__SetupStage(int, int, int, int, int, int, int);
void GXCallDisplayList(int, int);
void VertexStream__SetPositionArray(int, int, int, char*);
void VertexStream__SetTexCoordArray(int, int, int, char*);
void VertexStream__Enable(int);
void VertexStream__Disable(int);
}
extern "C" void fn_8023960C(void) {
    unsigned char c[4];
    fn_802BA2C4(0);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    float b = lbl_80380148[0];
    float a = lbl_80380144[0];
    MatrixStack__Ortho(0.0f, 1.0f, 0.0f, 1.0f, lbl_8038014C[0], 1.0f);
    fn_802BA2C4(1);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    RenderState__Change(2, 2);
    RenderState__Change(5, 0);
    RenderState__Change(0x17, 0);
    RenderState__Change(0x11, 0);
    c[0] = 0xff;
    c[1] = 0xff;
    c[2] = 0xff;
    c[3] = 0xff;
    RenderState__Change(0x16, Gfx__PackColor(c));
    TextureStageState__SetupStage(1, 0, 0, 0, 0, 0, 0);
    GXCallDisplayList(gGfxContext->p3c, gGfxContext->p40);
    VertexStream__SetPositionArray(3, 1, 0, lbl_803D570C);
    VertexStream__SetTexCoordArray(2, 1, 0, lbl_803D573C);
    VertexStream__Enable(0);
    VertexStream__Enable(3);
    VertexStream__Disable(1);
    VertexStream__Disable(2);
}
