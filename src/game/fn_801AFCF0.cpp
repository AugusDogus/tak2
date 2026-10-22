// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_8020CDD8(F32*);                  // in a1=9 out a1=9   re-orthonormalise a 3x3 matrix
void fn_8023BFA4(char*);                 // the transform changed
}
// Rebuilds the object's (o) orientation (+0x40) from its base orientation (+0x1f8) and its extra rotation (+0x228,
// normalised first): out[i][j] = sum over k of base[k][i] * extra[k][j]; then notifies the object.
extern "C" void fn_801AFCF0(char* o)
{
    F32* b = (F32*)(o + 0x228);
    fn_8020CDD8(b);
    F32* a = (F32*)(o + 0x1f8);
    F32* d = (F32*)(o + 0x40);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            d[i * 3 + j] = a[6 + i] * b[6 + j] + (a[i] * b[j] + a[3 + i] * b[3 + j]);
        }
    }
    fn_8023BFA4(o);
}
