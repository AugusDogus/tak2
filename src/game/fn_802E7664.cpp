// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern void *Heap_New(unsigned int size);
extern void *Heap_NewArray(unsigned int size);
extern char lbl_8038B3C8[];

void *CollPart__CreateStatics(char *self) {
    int zero;
    void *buf;
    int eight;
    int one;
    char *sub;
    void *items;

    *(GP(void) *)self = lbl_8038B3C8;
    zero = 0;
    buf = Heap_New(24);
    eight = 8;
    one = 1;
    sub = self + 4;
    items = Heap_NewArray(32);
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
