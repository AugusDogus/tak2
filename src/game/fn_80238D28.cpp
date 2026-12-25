#include "port/types.h"
extern "C" {
extern S32 lbl_803A93CC[];
void GXFlush(void);
void GXGetFifoPtrs(int a, S32* b, S32* c);
void GXEnableBreakPt(int a);
int gfxFifoHangCheck(int a);
void fn_802BA2C4(int a);
void MatrixStack__Pop(void);
void fn_802B23A0(int a);
}
// Boot-time audio/pad setup sequence.
extern "C" void fn_80238D28(void)
{
    int a;
    int b;
    GXFlush();
    GXGetFifoPtrs(lbl_803A93CC[0], &a, &b);
    GXEnableBreakPt(b);
    gfxFifoHangCheck(0);
    fn_802BA2C4(0);
    MatrixStack__Pop();
    fn_802BA2C4(1);
    MatrixStack__Pop();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Pop();
}
