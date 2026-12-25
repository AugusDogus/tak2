// ppcdiff-run: PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" void fn_8021D270(F32 *dst, GP(F32)*srcpp) {
    F32 *src = *srcpp;
    float tmp[4];
    float v0;
    float v1;
    float v2;
    float v3;
    float c0;
    float c1;
    unsigned int t0;
    unsigned int t1;
    unsigned int t2;
    unsigned int t3;
    if (src != 0) {
        v0 = src[1];
        v1 = src[3];
        v2 = src[4];
        v3 = src[6];
        tmp[0] = v0;
        tmp[1] = v1;
        tmp[2] = v2;
        tmp[3] = v3;
        t0 = ((U32*)tmp)[0];
        t1 = ((U32*)tmp)[1];
        t2 = ((U32*)tmp)[2];
        t3 = ((U32*)tmp)[3];
        ((U32*)dst)[1] = t1;
        ((U32*)dst)[2] = t2;
        ((U32*)dst)[3] = t3;
        ((U32*)dst)[0] = t0;
    } else {
        c0 = -10000.0f;
        c1 = 10000.0f;
        dst[0] = c0;
        dst[2] = c1;
        dst[1] = c0;
        dst[3] = c1;
    }
}
