#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
struct RenderMode { S32 x0; U16 fbWidth, efbHeight; };
extern "C" {
extern S32 lbl_803D6BF0[];               // force clear
extern GP(RenderMode) lbl_803A93D0[];       // current render mode
extern GP(char) lbl_80406098;               // external frame buffer
void RenderState__Change(int, int);              // set render state
void GXSetDispCopySrc(unsigned short, unsigned short, unsigned short, unsigned short);   // GXSetDispCopySrc
void GXSetDispCopyDst(unsigned short, unsigned short);              // GXSetDispCopyDst
void GXSetCopyClear(Color, unsigned);      // GXSetCopyClear
void GXSetColorUpdate(int);
void GXCopyDisp(char*, int);            // GXCopyDisp
}
// Copy the EFB (or the rect given as fractions of the screen) to the frame buffer, clearing it
// to col when flag 1 is set (or forced); flag 2 also sets render state 6 during the copy.
extern "C" void fn_802B39F8(int flags, Color* col, F32* rect)
{
    if (lbl_803D6BF0[0]) flags |= 1;
    if (!flags) return;
    if (flags & 2) RenderState__Change(6, 1);
    RenderMode* m = lbl_803A93D0[0];
    if (!rect) {
        GXSetDispCopySrc(0, 0, m->fbWidth, m->efbHeight);
    } else {
        GXSetDispCopySrc((U16)(m->fbWidth * rect[0]), (U16)(m->efbHeight * rect[1]), (U16)(m->fbWidth * rect[2]), (U16)(m->efbHeight * rect[3]));
    }
    GXSetDispCopyDst(0, 0);
    Color c;
    c.r = col->r;
    c.g = col->g;
    c.b = col->b;
    c.a = col->a;
    GXSetCopyClear(c, 0xffffff);
    if (!(flags & 1)) GXSetColorUpdate(0);
    if (flags & 2) RenderState__Change(6, 1);
    else RenderState__Change(6, 0);
    GXCopyDisp(lbl_80406098, 1);
    GXSetColorUpdate(1);
}
