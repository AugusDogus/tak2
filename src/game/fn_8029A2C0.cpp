#include "port/types.h"
struct Obj {
    S32 w0, w4, w8, wc, w10;
    S32 pad14[2];
    S32 w1c, w20;
    S32 pad24;
    S32 w28, w2c;
    S32 pad30;
    S32 w34[10];                         // +0x34..+0x58
    S32 a[5];                            // +0x5c..+0x6c
    S32 pad70[18];
    S32 wb8, wbc, wc0;
};
// Ctor: flags 0x20000, everything else zero.
extern "C" void fn_8029A2C0(Obj* o)
{
    o->w10 = 0x20000;
    o->w0 = 0; o->w4 = 0; o->w8 = 0; o->wc = 0;
    o->w1c = 0; o->w20 = 0; o->w28 = 0; o->w2c = 0;
    o->w34[0] = 0; o->w34[1] = 0; o->w34[2] = 0; o->w34[3] = 0; o->w34[4] = 0; o->w34[5] = 0; o->w34[6] = 0; o->w34[7] = 0; o->w34[8] = 0; o->w34[9] = 0;
    o->wb8 = 0; o->wbc = 0; o->wc0 = 0;
    for (int i = 4; i >= 0; i--) o->a[i] = 0;
}
