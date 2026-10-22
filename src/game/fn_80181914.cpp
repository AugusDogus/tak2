// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
static inline float Fabs(float x) { return __builtin_fabs(x); }
// World x / z bounds of an oriented box (o: half extents +0x6c, matrix pointer +0x7c, position pointer +0x80):
// out = { 0, min x, min z, max x, max z }. Returns 1.
extern "C" int fn_80181914(char* o, char* out)
{
    F(S32, out, 0) = 0;
    F32* e = (F32*)(o + 0x6c);
    F32* m = F(GP(F32), o, 0x7c);
    float rx = Fabs(m[0]) * e[0] + Fabs(m[3]) * e[1] + Fabs(m[6]) * e[2];
    F(F32, out, 4) = F(GP(F32), o, 0x80)[0] - rx;
    F(F32, out, 0xc) = F(GP(F32), o, 0x80)[0] + rx;
    m = F(GP(F32), o, 0x7c);
    float rz = Fabs(m[2]) * e[0] + Fabs(m[5]) * e[1] + Fabs(m[8]) * e[2];
    F(F32, out, 8) = F(GP(F32), o, 0x80)[2] - rz;
    F(F32, out, 0x10) = F(GP(F32), o, 0x80)[2] + rz;
    return 1;
}
