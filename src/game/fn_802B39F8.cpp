#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
struct RenderMode { S32 x0; U16 fbWidth, efbHeight; };
extern "C" {
extern S32 lbl_803D6BF0[];               // force clear
extern GP(RenderMode) lbl_803A93D0[];       // current render mode
extern GP(char) lbl_80406098;               // external frame buffer
void fn_802B1920(int, int);              // set render state
void fn_80320C3C(unsigned short, unsigned short, unsigned short, unsigned short);   // GXSetDispCopySrc
void fn_80320D34(int, int);              // GXSetDispCopyDst
void fn_80320FE0(Color*, unsigned);      // GXSetCopyClear (colour passed by address; in a1=1)
void fn_80323574(int);
void fn_80321274(char*, int);            // GXCopyDisp
}
// Copy the EFB (or the rect given as fractions of the screen) to the frame buffer, clearing it
// to col when flag 1 is set (or forced); flag 2 also sets render state 6 during the copy.
extern "C" void fn_802B39F8(int flags, Color* col, F32* rect)
{
    if (lbl_803D6BF0[0]) flags |= 1;
    if (!flags) return;
    if (flags & 2) fn_802B1920(6, 1);
    RenderMode* m = lbl_803A93D0[0];
    if (!rect) {
        fn_80320C3C(0, 0, m->fbWidth, m->efbHeight);
    } else {
        float w = (float)(int)m->fbWidth;
        float h = (float)(int)m->efbHeight;
        fn_80320C3C((int)(w * rect[0]), (int)(h * rect[1]), (int)(w * rect[2]), (int)(h * rect[3]));
    }
    fn_80320D34(0, 0);
    Color c;
    c.r = col->r;
    c.g = col->g;
    c.b = col->b;
    c.a = col->a;
    fn_80320FE0(&c, 0xffffff);
    if (!(flags & 1)) fn_80323574(0);
    if (flags & 2) fn_802B1920(6, 1);
    else fn_802B1920(6, 0);
    fn_80321274(lbl_80406098, 1);
    fn_80323574(1);
}
