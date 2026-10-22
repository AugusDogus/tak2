// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" { extern S32 lbl_80407054; void fn_8024FBB0(void* m, void* t, int v);}
// As fn_80200884 but ends with fn_8024FBB0(member, table, 10) and clears the states afterwards.
extern "C" void fn_80200E94(char* o)
{
    if (PORT_F(S32, o, 0x5e8) & 1) {
        int i = PORT_F(S32, o, 0x5f0);
        char* m = o + 0x40c;
        V3* p = (V3*)PORT_F(char*, o, 0x5f4) + i;
        if (i >= 0 && i < PORT_F(S32, m, 8)) {
            char* e = PORT_F(char*, m, 0x3c) + i * 0x6c;
            PORT_F(S32, e, 8) = 0;
            e = PORT_F(char*, m, 0x3c) + i * 0x6c;
            PORT_F(V3, e, 0xc) = *p;
        }
        int g = lbl_80407054;
        int j = PORT_F(S32, o, 0x5f0);
        if (j >= 0 && j < PORT_F(S32, m, 8)) PORT_F(S32, PORT_F(char*, m, 0x3c) + j * 0x6c, 4) = g;
        fn_8024FBB0(m, PORT_F(char*, o, 0x5f4), 10);
        PORT_F(S32, o, 0x630) = 0;
        PORT_F(S32, o, 0x5ec) = 0;
    }
}
