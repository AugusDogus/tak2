#include "port/types.h"
extern "C" {
extern S32 lbl_804056A0;
void fn_801C2EC4(int g, int h, int a, S32* out, int z, int c, int owner);   // last argument = the owner object o (r9/r10 in the original; PORT proto_asm 2026-10-06)
}
// Sets *out = v and forwards it (with an extra argument c) with the handle at +0x1c.
extern "C" void fn_801CDCD0(char* o, S32* out, int a, int v, int c)
{
    *out = v;
    if (PORT_F(S32, o, 0x1c)) {
        fn_801C2EC4(lbl_804056A0, PORT_F(S32, o, 0x1c), a, out, 0, c, (int)PORT_ADDR(o));
    }
}
