#include "port/types.h"
#include "game/vtab.h"
struct G { char a[0x10]; S32 p10; S32 p14; char b[8]; S32 p20; S32 p24; char c[0xf0]; S32 pb14; };
struct Col { U8 r, g, b, a; };
extern "C" {
extern S32 lbl_803D6C3C[];
extern GP(G) gGfxContext;
extern F32 lbl_80383D2C[], lbl_80383D30[], lbl_80383D34[];
void fn_802B23A0(int a);
void fn_802BA2C4(int a);
void MatrixStack__LoadIdentity(void);
void MatrixStack__Translate(float a, float b, float c);
void MatrixStack__Scale(float a, float b, float c);
void GXCallDisplayList(void* p, int a);
void Gfx__SetMaterialChannel(G* g, int b, Col* c);
}
extern "C" void fn_802992B4(int on)
{
    lbl_803D6C3C[0] = 1;
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__LoadIdentity();
    if (on) {
        MatrixStack__Translate(lbl_80383D2C[0], lbl_80383D2C[0], lbl_80383D30[0]);
        MatrixStack__Scale(lbl_80383D2C[0], lbl_80383D2C[0], lbl_80383D34[0]);
    }
    G* g = gGfxContext;
    char* p = (char*)g->p14;
    if (g->p20 == 0 && g->p10 != (int)PORT_ADDR(p)) {   // guest address (a host pointer does not fit an int)
        GXCallDisplayList(p, *(S32*)(p + 0xb14));
        g->p10 = (int)PORT_ADDR(p);
    }
    int one = 1;
    gGfxContext->p20 = one;
    Col c;
    c.r = -1; c.g = -1; c.b = -1; c.a = -1;

    Gfx__SetMaterialChannel(gGfxContext, 0, &c);
    gGfxContext->p24 = 1;
}
