// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct Flag { S32 bits; };   // flag constants are one-member structs
extern "C" { extern const Flag lbl_80407054; }
// When bit 0 is set: stores the value at +0x5f8, marks the current entry with the global flag and moves to state 1.
extern "C" void fn_80200950(char* o, int v)
{
    if (PORT_F(S32, o, 0x5e8) & 1) {
        int i = PORT_F(S32, o, 0x5f0);
        char* m = o + 0x40c;
        PORT_F(S32, o, 0x5f8) = v;
        int g = lbl_80407054.bits;
        if (i >= 0 && i < PORT_F(S32, m, 8)) PORT_F(S32, PORT_F(char*, m, 0x3c) + i * 0x6c, 4) = g;
        PORT_F(S32, o, 0x5ec) = 1;
    }
}
