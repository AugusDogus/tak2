// ppcdiff-run: PPC_ARGS=f3=0.0 PPC_POKE=a1+0x2f4=0,a1+0x2fc=0
// ppcdiff-run: PPC_ARGS=f3=0.0 PPC_POKE=a1+0x2f4=0,a1+0x2fc=0x3f800000
// ppcdiff-run: PPC_ARGS=f3=0.0 PPC_POKE=a1+0x2f4=0x3f800000
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" { extern F32 lbl_8037DC30[]; }
// Starts a ramp of channel y: target = a * scale (+0x2d4); records the state and the per-step delta.
extern "C" void fn_80206A54(char* o, float a, float b, float c, int id)
{
    float t = a * PORT_F(F32, o, 0x2d4);
    if (PORT_F(F32, o, 0x2c8) == t) return;
    float k = lbl_8037DC30[0];
    PORT_F(F32, o, 0x2e0) = t;
    char* v = o + 0x2f4;
    int nz = 0;
    PORT_F(F32, v, 4) = c;
    if (PORT_F(F32, o, 0x2f4) != k || c != k || PORT_F(F32, v, 8) != k) nz = 1;
    PORT_F(S32, o, 0x230) = id;
    PORT_F(S32, o, 0x228) = nz;
    PORT_F(S32, o, 0x224) = 1;
    PORT_F(F32, o, 0x2ec) = (t - PORT_F(F32, o, 0x2c8)) / b;
}
