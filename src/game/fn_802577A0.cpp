#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern char lbl_80381108[]; }
// Initialises the table object: -1 fill of 64 entries, capacity fields and flags.
extern "C" void fn_802577A0(char* o)
{
    PORT_F(S32, o, 0x14) = -0x40;
    PORT_F(char*, o, 0) = lbl_80381108;
    int z = 0;
    PORT_F(S32, o, 4) = z;
    int m = -1;
    S32* p = (S32*)(o + 0x118);
    PORT_F(S32, o, 0x10) = m;
    PORT_F(S32, o, 0x18) = 1;
    PORT_F(S32, o, 8) = m;
    for (int i = 0; i < 0x40; i++) {
        *p = -1;
        p--;
    }
}
