#include "port/types.h"
extern "C" { extern S32 lbl_8040705C, lbl_80407060; }
// When both bits 0x11 are set, marks the entry of the current index with the combined flags and moves to state 2; clears +0x630.
extern "C" void fn_80200640(char* o)
{
    if ((PORT_F(S32, o, 0x5e8) & 0x11) == 0x11) {
        int g = lbl_8040705C | lbl_80407060;
        char* m = o + 0x40c;
        int i = PORT_F(S32, o, 0x5f0);
        if (i >= 0 && i < PORT_F(S32, m, 8)) PORT_F(S32, PORT_F(char*, m, 0x3c) + i * 0x6c, 4) = g;
        PORT_F(S32, o, 0x5ec) = 2;
    }
    PORT_F(S32, o, 0x630) = 0;
}
