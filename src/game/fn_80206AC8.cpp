// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" { extern F32 lbl_8037DC34[]; }
// Starts a ramp of channel z: target = a * scale (+0x2d8); records the state and the per-step delta.
extern "C" void fn_80206AC8(char* o, float a, float b, float c, int id)
{
    float t = a * PORT_F(F32, o, 0x2d8);
    if (PORT_F(F32, o, 0x2cc) == t) return;
    float k = lbl_8037DC34[0];
    PORT_F(F32, o, 0x2e4) = t;
    char* v = o + 0x2f4;
    int nz = 0;
    PORT_F(F32, v, 8) = c;
    if (PORT_F(F32, o, 0x2f4) != k || PORT_F(F32, v, 4) != k || c != k) nz = 1;
    PORT_F(S32, o, 0x234) = id;
    PORT_F(S32, o, 0x228) = nz;
    PORT_F(S32, o, 0x224) = 1;
    PORT_F(F32, o, 0x2f0) = (t - PORT_F(F32, o, 0x2cc)) / b;
}
