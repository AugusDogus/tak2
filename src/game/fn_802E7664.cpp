// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern void *fn_801BB8D8(unsigned int size);
extern void *fn_801BB95C(unsigned int size);
extern char lbl_8038B3C8[];

void *fn_802E7664(char *self) {
    int zero;
    void *buf;
    int eight;
    int one;
    char *sub;
    void *items;

    *(GP(void) *)self = lbl_8038B3C8;
    zero = 0;
    buf = fn_801BB8D8(24);
    eight = 8;
    one = 1;
    sub = self + 4;
    items = fn_801BB95C(32);
    *(GP(void) *)buf = items;
    *(GP(void) *)(self + 4) = buf;
    *(S32 *)((char *)buf + 4) = zero;
    *(S32 *)((char *)buf + 8) = eight;
    *(S32 *)((char *)buf + 16) = zero;
    *(S32 *)((char *)buf + 20) = zero;
    *(S32 *)((char *)buf + 12) = eight;
    *(S32 *)(sub + 4) = one;
    *(S32 *)(*(GP(char) *)(self + 4) + 20) = one;
    return self;
}
}
