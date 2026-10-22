#include "port/types.h"
extern "C" {
extern S32 lbl_804056A0;
void fn_801C29D8(int g, int h, int a, F32* out, int z1, int z2, int c, int owner);   // last argument = the owner object o (r9/r10 in the original; PORT proto_asm 2026-10-06)
}
// Sets the F32 *out = x and forwards it with the handle at +0x1c (when there is one) to the sound system.
extern "C" void fn_801CDC3C(char* o, F32* out, int a, int c, float x)
{
    *out = x;
    if (PORT_F(S32, o, 0x1c)) {
        fn_801C29D8(lbl_804056A0, PORT_F(S32, o, 0x1c), a, out, 0, 0, c, (int)PORT_ADDR(o));
    }
}
