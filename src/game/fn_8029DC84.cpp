#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
struct Node { GP(Node) next; };
struct Pass { char pad[0x10]; GP(Node) head; char pad14[0x10]; S32 enabled; char pad28[8]; S32 x30; };
struct Target { char pad[0xb14]; S32 xb14; };
struct Render { char pad[0x10]; GP(Target) cur; char pad14[4]; GP(Target) main; char pad1c[4]; S32 locked; };
extern "C" {
extern Pass lbl_803D6D1C;
extern GP(Render) gGfxContext;
extern F32 lbl_803A9074[4];            // clear colour (rgba floats)
int fn_8028B3F8(void);
void fn_802BA2C4(int);
void MatrixStack__Push(void);
void RenderState__Change(int, int);              // set render state
void fn_802B1D28(int);                   // mark state dirty
void fn_802B1D44(int);                   // clear state dirty
int fn_802B2174(void);                   // channel count
void TextureStageState__Change(int, int, int);
void fn_802B2524(int, int);
int Gfx__PackColorFromFloats(F32*);                 // pack rgba floats
int fn_802B1C34(int);                    // render state value
void fn_802B209C(Color*, int);            // unpack colour  // out a1=1
void GXSetTevColor(int, Color);
void GXCallDisplayList(Target*, int);
void fn_802C00A0(int);
void fn_802C00B0(int);
void fn_8029DED4(Node*);                 // draw one
void MatrixStack__Pop(void);
void fn_802BA074(void);
void fn_802B256C(void);
}
// Draw the overlay pass list with its own render state.
extern "C" void fn_8029DC84(void)
{
    Pass* p = &lbl_803D6D1C;
    if (!p->enabled) return;
    if (!fn_8028B3F8()) return;
    p->x30 = 0;
    if (!p->head) return;
    fn_802BA2C4(0);
    MatrixStack__Push();
    RenderState__Change(5, 0);
    fn_802B1D28(5);
    RenderState__Change(6, 0);
    fn_802B1D28(6);
    RenderState__Change(0x17, 0);
    fn_802B1D28(0x17);
    for (int i = fn_802B2174() - 1; i >= 0; i--) {
        TextureStageState__Change(i, 0, 0);
        fn_802B2524(i, 0);
        TextureStageState__Change(i, 2, 0);
        fn_802B2524(i, 2);
    }
    float c[4];
    c[0] = lbl_803A9074[0];
    c[1] = lbl_803A9074[1];
    c[2] = lbl_803A9074[2];
    c[3] = lbl_803A9074[3];
    RenderState__Change(0x16, Gfx__PackColorFromFloats(c));
    fn_802B1D28(0x16);
    RenderState__Change(3, 1);
    fn_802B1D28(3);
    Color rc;
    fn_802B209C(&rc, fn_802B1C34(0x16));
    Color col;
    col.r = rc.r;
    col.g = rc.g;
    col.b = rc.b;
    col.a = rc.a;
    GXSetTevColor(3, col);
    Render* r = gGfxContext;
    Target* t = r->main;
    if (!r->locked && r->cur != t) {
        GXCallDisplayList(t, t->xb14);
        r->cur = t;
    }
    gGfxContext->locked = 1;
    fn_802C00A0(-1);
    for (Node* n = lbl_803D6D1C.head; n; n = n->next) fn_8029DED4(n);
    fn_802BA2C4(0);
    MatrixStack__Pop();
    fn_802BA074();
    fn_802B1D44(5);
    fn_802B1D44(6);
    fn_802B1D44(0x17);
    fn_802B1D44(0x16);
    fn_802B1D44(3);
    fn_802B256C();
    gGfxContext->locked = 0;
    fn_802C00B0(-1);
}
