// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct { GP(char) arr; S32 f4; S32 f8; S32 f12; S32 f16; S32 f20; } Pool;

void *Heap_New(unsigned int size);
void *Heap_NewArray(unsigned int size);

char *Water__Construct(char *self) {
    Pool *pool;
    Pool *pool2;
    char *p12;
    int one = 1;
    int zero = 0;
    int eight;

    pool = (Pool *)Heap_New(24);
    eight = 8;
    p12 = (char *)self + 12;
    pool->arr = (char *)Heap_NewArray(32);
    PORT_F(GP(Pool), self, 0) = pool;
    ((S32 *)self)[1] = one;
    pool->f4 = zero;
    pool->f8 = eight;
    pool->f16 = zero;
    pool->f20 = zero;
    pool->f12 = eight;
    pool2 = (Pool *)Heap_New(24);
    pool2->arr = (char *)Heap_NewArray(4);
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
