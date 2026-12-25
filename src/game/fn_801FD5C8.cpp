// ppcdiff-run: PPC_VRET=0 PPC_POKE=a1+0x8c=0,a1+0x2c=0x40a00000,a1+0x30=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: PPC_VRET=0 PPC_POKE=a1+0x8c=0,a1+0x2c=0x40a00000,a1+0x30=0x3f800000 PPC_ARGS=f1=10.0
// ppcdiff-run: PPC_VRET=1 PPC_POKE=a1+0x8c=0
// ppcdiff-run: PPC_POKE=a1+0x8c=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=1
#include "port/types.h"
#include "game/vtab.h"
struct Ow { char d[0xa0]; VS8(a) VS8(b) VS1(c) virtual float Value(float f); VS5(d) virtual int Fixed(); };
// Steps the value at +0x2c down by the rate (+0x30) unless fixed (+0x8c / virtual query), clamping it to the floor; otherwise takes the virtual value.
extern "C" void fn_801FD5C8(char* o, float f)
{
    if (!PORT_F(S32, o, 0x8c) && !((Ow*)o)->Fixed()) {
        float k = 0.0f;
        float r = PORT_F(F32, o, 0x2c) - PORT_F(F32, o, 0x30) * f;
        PORT_F(F32, o, 0x2c) = r;
        if (!(r > k)) PORT_F(F32, o, 0x2c) = 1.0f;
    } else {
        PORT_F(F32, o, 0x2c) = ((Ow*)o)->Value(f);
    }
}
