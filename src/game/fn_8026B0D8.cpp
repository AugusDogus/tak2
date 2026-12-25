// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int SoundEffectParams__ComputeOcclusion(char *arg0, int arg1, int arg2, F32 *out1, F32 *out2) {
    char buf[16];
    unsigned char flag;
    char *v;
    int r29;
    float thr;
    int idx;
    float one;
    one = 1.0f;
    *out1 = one;
    *out2 = one;
    v = PORT_F(GP(char), arg0, 0x800);
    if (PORT_FNAT(int, (char *, int, int), v, 0x14)(arg0 + PORT_F(S16, v, 0x10), arg1, arg2) == 0) {
        return 1;
    }
    r29 = 1;
    thr = 1e-07f;
    while (r29 != 0) {
        if (PORT_FNAT(int, (char *, char *, unsigned char *), PORT_F(GP(char), arg0, 0x800),
                      0x1C)(arg0 + PORT_F(S16, PORT_F(GP(char), arg0, 0x800), 0x18), buf, &flag) == 0) {
            break;
        }
        idx = flag * 8;
        *out1 *= *(F32 *)((char *)arg0 + idx);
        *out2 *= *(F32 *)((char *)arg0 + idx + 4);
        r29 = (__builtin_fabsf(*out1) >= thr);
    }
    v = PORT_F(GP(char), arg0, 0x800);
    PORT_FNAT(void, (char *), v, 0x24)(arg0 + PORT_F(S16, v, 0x20));
    return r29;
}
}
