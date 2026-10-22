#include "port/types.h"
extern "C" {
extern S32 lbl_804056A0;
void fn_801C26E8(int g, int h, int a, S32* out, int z1, int z2, int k, int owner);   // last argument = the owner object o (r9/r10 in the original; PORT proto_asm 2026-10-06)
}
// Sets *out = v and forwards it with the handle at +0x1c.
// mn/mx (r7/r8) are not used; k (r9, -1 at the callers seen) is forwarded.
extern "C" void fn_801CDC88(char* o, S32* out, int a, int v, int mn, int mx, int k)
{
    *out = v;
    if (PORT_F(S32, o, 0x1c)) {
        fn_801C26E8(lbl_804056A0, PORT_F(S32, o, 0x1c), a, out, 0, 0, k, (int)PORT_ADDR(o));
    }
}
