#include "port/types.h"
extern "C" {
extern S32 lbl_803D6BF0[];               // force clear
short TextureMgr__CaptureScreenTexture(int, int, float);
int fn_802B85E0(void);
int fn_802B1F64(float);
void fn_802B1D44(int);
int fn_802B1C34(int);
void RenderState__Change(int, int);
void Distort__DrawMesh(char*, int, void*);
}
// Draws the object (8030B54C) with render states set up around it: state 6 is saved, cleared and restored unless the
// force-clear flag is on. With the flag on, `saved` is never set (retail passes whatever is in the register).
extern "C" void Distort__RenderInstance(char* o, int unused, void* ctx)
{
    short tex;
    int saved;
    if (!lbl_803D6BF0[0]) {
        tex = TextureMgr__CaptureScreenTexture(0, 0, 1.0f);
        fn_802B1D44(6);
        saved = fn_802B1C34(6);
        RenderState__Change(6, 0);
        RenderState__Change(5, 1);
        RenderState__Change(0x11, 0);
    } else {
        tex = fn_802B85E0();
    }
    RenderState__Change(0x1e, fn_802B1F64(1.0f));
    Distort__DrawMesh(o, tex, ctx);
    RenderState__Change(6, saved);
    RenderState__Change(5, 1);
    RenderState__Change(0x11, 1);
    RenderState__Change(3, 1);
}
