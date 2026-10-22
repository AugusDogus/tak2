#include "port/types.h"
extern "C" {
extern char lbl_8037B9B8[];   // vtable
extern const F32 lbl_8037B1CC[];
extern const F32 lbl_8037B1D0[];
}
// Constructor: vptr, four cleared slots at +0x40, count 0, scale at +8, six zero floats at +0xc..+0x20, id -1. Returns this.
extern "C" void* fn_801CD438(char* o)
{
    PORT_F(void*, o, 0) = lbl_8037B9B8;
    for (int i = 3; i >= 0; i--) PORT_F(S32, o, 0x40 + i * 4) = 0;
    PORT_F(S32, o, 0x3c) = 0;
    PORT_F(F32, o, 8) = lbl_8037B1CC[0];
    F32* q = (F32*)(o + 0x20);
    for (int i = 0; i < 6; i++) {
        *q = lbl_8037B1D0[0];
        q--;
    }
    PORT_F(S32, o, 4) = -1;
    return o;
}
