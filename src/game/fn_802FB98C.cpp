// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct { GP(char) arr; S32 f4; S32 f8; S32 f12; S32 f16; S32 f20; } Pool;

void *fn_801BB8D8(unsigned int size);
void *fn_801BB95C(unsigned int size);

char *fn_802FB98C(char *self) {
    Pool *pool;
    Pool *pool2;
    char *p12;
    int one = 1;
    int zero = 0;
    int eight;

    pool = (Pool *)fn_801BB8D8(24);
    eight = 8;
    p12 = (char *)self + 12;
    pool->arr = (char *)fn_801BB95C(32);
    PORT_F(GP(Pool), self, 0) = pool;
    ((S32 *)self)[1] = one;
    pool->f4 = zero;
    pool->f8 = eight;
    pool->f16 = zero;
    pool->f20 = zero;
    pool->f12 = eight;
    pool2 = (Pool *)fn_801BB8D8(24);
    pool2->arr = (char *)fn_801BB95C(4);
    PORT_F(GP(Pool), p12, 0) = pool2;
    pool2->f8 = one;
    pool2->f12 = one;
    pool2->f16 = zero;
    pool2->f20 = zero;
    pool2->f4 = zero;
    ((S32 *)p12)[1] = one;
    ((S32 *)self)[2] = zero;
    return self;
}
}
