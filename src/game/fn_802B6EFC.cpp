// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" void fn_802706B4(void*, float, float, int, float, float, float, float);
extern "C" void View__UpdateFrustum(char* v)
{
    PORT_F(S32, v, 0x88) = 0;
    fn_802706B4(v + 0x8c, PORT_F(F32, v, 0), PORT_F(F32, v, 4), PORT_F(S32, v, 0x18), PORT_F(F32, v, 0x10), PORT_F(F32, v, 0x14), PORT_F(F32, v, 8), PORT_F(F32, v, 0xc));
}
