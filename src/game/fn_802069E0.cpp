// ppcdiff-run: PPC_ARGS=f3=0.0 PPC_POKE=a1+0x2f8=0,a1+0x2fc=0
// ppcdiff-run: PPC_ARGS=f3=0.0 PPC_POKE=a1+0x2f8=0,a1+0x2fc=0x3f800000
// ppcdiff-run: PPC_ARGS=f3=0.0 PPC_POKE=a1+0x2f8=0x3f800000
#include "port/types.h"
extern "C" { extern F32 lbl_8037DC2C[]; }
// Starts a ramp of channel x: target = a * scale (+0x2d0); records the state and the per-step delta.
extern "C" void fn_802069E0(char* o, float a, float b, float c, int id)
{
    float t = a * PORT_F(F32, o, 0x2d0);
    if (PORT_F(F32, o, 0x2c4) == t) return;
    float k = lbl_8037DC2C[0];
    PORT_F(F32, o, 0x2dc) = t;
    char* v = o + 0x2f4;
    int nz = 0;
    PORT_F(F32, o, 0x2f4) = c;
    if (c != k || PORT_F(F32, v, 4) != k || PORT_F(F32, v, 8) != k) nz = 1;
    PORT_F(S32, o, 0x22c) = id;
    PORT_F(S32, o, 0x228) = nz;
    PORT_F(S32, o, 0x224) = 1;
    PORT_F(F32, o, 0x2e8) = (t - PORT_F(F32, o, 0x2c4)) / b;
}
