// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
extern "C" { extern F32 lbl_8037DBFC[]; }
// Sets component y (+0x74) and the constant in the vector at +0x2b8, then flags whether the vector is non-zero.
extern "C" void fn_802066D8(char* o, float f)
{
    float k = lbl_8037DBFC[0];
    PORT_F(F32, o, 0x74) = f;
    int nz = 0;
    char* v = o + 0x2b8;
    PORT_F(F32, v, 4) = k;
    if (PORT_F(F32, o, 0x2b8) != k || PORT_F(F32, v, 8) != k) nz = 1;
    PORT_F(S32, o, 0x218) = nz;
}
