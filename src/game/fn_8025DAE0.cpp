// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
char * Heap_NewArray(int);
int fn_8025FF6C(void *);
extern S32 lbl_80382210[];

void *MusicStreamQueue__Construct(void *arg0) {
    int eight;
    void *arr;
    int zero = 0;
    int four;

    arr = (char *)arg0 + 0xB4;
    fn_8025FF6C(arg0);
    eight = 8;
    PORT_F(GP(void), arg0, 0xB0) = lbl_80382210;
    four = 4;
    PORT_F(GP(void), arg0, 0xB4) = Heap_NewArray(0x280);
    PORT_F(S32, arr, 8) = eight;
    PORT_F(S32, arr, 12) = four;
    PORT_F(S32, arr, 4) = zero;
    PORT_F(S32, arr, 16) = zero;
    PORT_F(S32, arr, 0x14) = 1;
    return arg0;
}
}
