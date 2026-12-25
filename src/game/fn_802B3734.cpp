#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
struct Gfx { S32 width; S32 height; char pad08[0x4c]; S32 fade; U32 blur; };
struct TexCoord { F32 u, v; };
struct Render { char pad[0x3c]; GP(char) efb; S32 efbArg; };
extern "C" {
extern Gfx gScreenWidth;
extern F32 lbl_803DA594[];             // matrix
extern TexCoord lbl_803DA5C4[4];            // quad texture coordinates
extern GP(Render) gGfxContext;
int fn_802B7DF8(void);
void fn_802BA2C4(int);                   // select matrix
void MatrixStack__Push(void);                  // push
void MatrixStack__Pop(void);                  // pop
void MatrixStack__LoadIdentity(void);                  // identity
void MatrixStack__Ortho(float, float, float, float, float, float);   // ortho
void fn_802B23A0(int);
void VertexStream__SetPositionArray(int, int, int, F32*);
void VertexStream__SetTexCoordArray(int, int, int, struct TexCoord*);
void VertexStream__Enable(int);
void VertexStream__Disable(int);
void RenderState__Change(int, int);              // set render state
int Gfx__PackColor(Color*);                 // pack colour
void DCFlushRange(void*, int);
int fn_802B7B4C(void);
void TextureStageState__SetupStage(int, int, int, int, int, int, int);
void GXCallDisplayList(char*, int);
void fn_802B8FE0(int, int, int);
}
static inline int Min(int a, int b) { if (a < b) return a; return b; }
// Draw the screen-blur overlay: the copied frame, shrunk by blur/8 pixels, with alpha 2 * fade.
extern "C" void fn_802B3734(void)
{
    Gfx* g = &gScreenWidth;
    if (!g->fade) return;
    if (!fn_802B7DF8()) return;
    fn_802BA2C4(0);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    MatrixStack__Ortho(0.0f, 1.0f, 0.0f, 1.0f, -1.0f, 1.0f);
    fn_802BA2C4(1);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    VertexStream__SetPositionArray(3, 1, 0, lbl_803DA594);
    VertexStream__SetTexCoordArray(2, 1, 0, lbl_803DA5C4);
    VertexStream__Enable(0);
    VertexStream__Enable(3);
    VertexStream__Disable(1);
    VertexStream__Disable(2);
    RenderState__Change(2, 2);
    RenderState__Change(5, 0);
    RenderState__Change(0x17, 0);
    Color c;
    c.r = -1;
    c.g = -1;
    c.b = -1;
    c.a = Min(g->fade * 2, 0xff);
    RenderState__Change(0x16, Gfx__PackColor(&c));
    float d = (float)g->blur * 0.125f;
    float u = d / (float)g->width;
    float v = d / (float)g->height;
    lbl_803DA5C4[0].u = u;
    lbl_803DA5C4[1].v = v;
    lbl_803DA5C4[0].v = v;
    lbl_803DA5C4[3].u = u;
    lbl_803DA5C4[1].u = 1.0 - u;
    lbl_803DA5C4[2].u = 1.0 - u;
    lbl_803DA5C4[2].v = 1.0 - v;
    lbl_803DA5C4[3].v = 1.0 - v;
    DCFlushRange(lbl_803DA5C4, 0x20);
    TextureStageState__SetupStage(0, 1, fn_802B7B4C(), 3, 0, 0, 1);
    TextureStageState__SetupStage(1, 0, 0, 0, 0, 0, 0);
    GXCallDisplayList(gGfxContext->efb, gGfxContext->efbArg);
    fn_802B8FE0(5, 0, 4);
    fn_802BA2C4(0);
    MatrixStack__Pop();
    fn_802BA2C4(1);
    MatrixStack__Pop();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Pop();
}
