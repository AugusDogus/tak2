#include "port/types.h"
extern "C" {
extern S32 lbl_803D6BF0[];               // force clear
short fn_802B7C6C(int, int, float);
int fn_802B85E0(void);
int fn_802B1F64(float);
void fn_802B1D44(int);
int fn_802B1C34(int);
void fn_802B1920(int, int);
void fn_8030B54C(char*, int, void*);
}
// Draws the object (8030B54C) with render states set up around it: state 6 is saved, cleared and restored unless the
// force-clear flag is on. With the flag on, `saved` is never set (retail passes whatever is in the register).
extern "C" void fn_8030B808(char* o, int unused, void* ctx)
{
    short tex;
    int saved;
    if (!lbl_803D6BF0[0]) {
        tex = fn_802B7C6C(0, 0, 1.0f);
        fn_802B1D44(6);
        saved = fn_802B1C34(6);
        fn_802B1920(6, 0);
        fn_802B1920(5, 1);
        fn_802B1920(0x11, 0);
    } else {
        tex = fn_802B85E0();
    }
    fn_802B1920(0x1e, fn_802B1F64(1.0f));
    fn_8030B54C(o, tex, ctx);
    fn_802B1920(6, saved);
    fn_802B1920(5, 1);
    fn_802B1920(0x11, 1);
    fn_802B1920(3, 1);
}
