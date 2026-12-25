// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void * Heap_NewArray(unsigned int);
void memset(void *, int, unsigned int);

void *GroundDecalMgr__Construct(void *self) {
    int four = 4;
    int zero = 0;
    void *buf;
    int one = 1;
    void *buf_b;
    buf = Heap_NewArray(32);
    PORT_F(GP(void), self, 0) = buf;
    PORT_F(S32, self, 0x10) = one;
    PORT_F(S32, self, 4) = zero;
    PORT_F(S32, self, 8) = four;
    PORT_F(S32, self, 0xC) = four;
    PORT_F(S32, self, 0x14) = zero;
    if (buf) {
        memset(buf, 0, 32);
    }
    buf_b = (char *)self + 0x18;
    PORT_F(S32, buf_b, 4) = zero;
    PORT_F(S32, self, 0x18) = zero;
    PORT_F(S32, buf_b, 8) = zero;
    PORT_F(S32, buf_b, 0xC) = zero;
    return self;
}
}
