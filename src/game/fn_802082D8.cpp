#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" { extern F32 lbl_8037DC6C[]; }
// Stores the vector at +0x308 and the id at +0x240, and flags whether the vector is non-zero (+0x23c).
extern "C" void fn_802082D8(char* o, V3* p, int n)
{
    int nz = 0;
    PORT_F(V3, o, 0x308) = *p;
    PORT_F(S32, o, 0x240) = n;
    float k = lbl_8037DC6C[0];
    F32* f = (F32*)p;
    if (f[0] != k || f[1] != k || f[2] != k) nz = 1;
    PORT_F(S32, o, 0x23c) = nz;
}
