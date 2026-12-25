#include "port/types.h"
extern "C" {
extern S32 gConsole;
int fn_801C3164(int g, int h, int a, F32* out, int z1, int z2, int c, int owner);   // last argument = the owner object o (r9/r10 in the original; PORT proto_asm 2026-10-06)
}
// Sets the three floats out[0..2] and forwards them with the handle at +0x1c.
extern "C" void TuningTable__AddVector(char* o, F32* out, int a, int c, float x, float y, float z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
    if (PORT_F(S32, o, 0x1c)) {
        fn_801C3164(gConsole, PORT_F(S32, o, 0x1c), a, out, 0, 0, c, (int)PORT_ADDR(o));
    }
}
