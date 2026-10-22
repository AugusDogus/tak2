// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" { extern S32 lbl_80407054; }
// Entry commit when bit 0 is set and state is non-zero: stores the pending record in the current entry and marks it with the global flag; clears both states.
extern "C" void fn_802007D0(char* o)
{
    if (PORT_F(S32, o, 0x5e8) & 1) {
    if (PORT_F(S32, o, 0x5ec)) {
    int i = PORT_F(S32, o, 0x5f0);
    char* m = o + 0x40c;
    V3* p = (V3*)PORT_F(char*, o, 0x5f4) + i;
    {
        if (i >= 0 && i < PORT_F(S32, m, 8)) {
            char* e = PORT_F(char*, m, 0x3c) + i * 0x6c;
            PORT_F(S32, e, 8) = 0;
            e = PORT_F(char*, m, 0x3c) + i * 0x6c;
            PORT_F(V3, e, 0xc) = *p;
        }
    }
    int g = lbl_80407054;
    int j = PORT_F(S32, o, 0x5f0);
    if (j >= 0 && j < PORT_F(S32, m, 8)) PORT_F(S32, PORT_F(char*, m, 0x3c) + j * 0x6c, 4) = g;
    PORT_F(S32, o, 0x630) = 0;
    PORT_F(S32, o, 0x5ec) = 0;
    }
    }
}
