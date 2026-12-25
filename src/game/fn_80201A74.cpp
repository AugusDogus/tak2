// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float sqrtf(float);
float logf(float);
extern F32 lbl_8037D338[];
extern F32 lbl_8037D33C[];
extern F32 lbl_8037D340[];
extern F32 kFloatMax;
int RopeCatenaryFunction__Setup(void *arg0, float farg0, float farg1, float farg2) {
    float sqs, kps;
    float k;
    float c1;
    float c3;
    float s78;
    float t, sq, kp, res;
    unsigned int e1, e2;
    int r;
    if (farg0 <= __builtin_fabsf(farg2) || ((c1 = lbl_8037D338[0]), !(farg1 >= c1))) {
        return 0;
    }
    k = farg2 / farg0;
    s78 = lbl_8037D33C[0];
    PORT_F(F32, arg0, 4) = farg0;
    PORT_F(F32, arg0, 8) = farg1 * s78;
    t = (c3 = lbl_8037D340[0]) - k * k;
    if (t <= c1) {
        goto useSDA;
    }
    sq = sqrtf(t);
    sqs = sq;
    kp = k + c3;
    kps = kp;
    e1 = ((*(U32 *)&sqs) >> 23) & 0xFFU;
    if (e1 != 0) {
        e2 = ((*(U32 *)&kps) >> 23) & 0xFFU;
        r = (e2 >= e1 + 127);
    } else {
        r = 1;
    }
    if (r == 0) {
        goto doLog;
    }
useSDA:
    res = kFloatMax;
    goto done;
doLog:
    res = logf(kp / sq);
done:
    PORT_F(F32, arg0, 12) = res;
    return 1;
}
}
