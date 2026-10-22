// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RETSEQ=fn_801CDEFC=100/2000/15000 PPC_RETF=fn_801CDFCC=0.5
// ppcdiff-run: --sane PPC_RET=fn_801CDEFC=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405F88;                 // random seed
int fn_801CDEFC(S32*, int, int);         // random integer in a range
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
}
// Random point near `base` for the swarm (s): three random weights (0..20000 each, normalised by their sum)
// scaled by a random factor 0..1 and the spread +0x5e8, added to base. Returned through out.
extern "C" Vec3f* fn_800B1768(Vec3f* out, char* s, Vec3f* base)
{
    S32 a = fn_801CDEFC(&lbl_80405F88, 0, 20000);
    S32 b = fn_801CDEFC(&lbl_80405F88, 0, 20000);
    S32 c = fn_801CDEFC(&lbl_80405F88, 0, 20000);
    float sum = (float)(a + b + c);
    float wx = (float)a / sum, wy = (float)b / sum, wz = (float)c / sum;
    float r = fn_801CDFCC(&lbl_80405F88, 0.0f, 1.0f);
    float k = F(F32, s, 0x5e8);
    float x = wx * r * k + base->x;
    float y = wy * r * k + base->y;
    float z = wz * r * k + base->z;
    out->y = y;
    out->z = z;
    out->x = x;
    return out;
}
