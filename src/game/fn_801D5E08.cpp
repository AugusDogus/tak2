// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_802AB564(void *, int, int);
void fn_802A5998(void *, int, int);
int fn_802AB650(void *, int);
void fn_802A5A0C(void *, int, int);
void fn_801D5E08(void *arg0, int arg1, int arg2, int arg3, int arg4) {
    int temp_r24;
    int temp_r28;
    int temp_r30;
    int temp_r29;
    int temp_r3;
    void *temp_r9;
    void *temp_r9_2;

    temp_r9 = PORT_F(GP(void), arg0, 0xFC);
    temp_r24 = PORT_F(U8, temp_r9, 4) & 8;
    if (temp_r24 == 0) {
        temp_r30 = PORT_F(S32, temp_r9, 0xC);
        temp_r29 = PORT_F(S32, temp_r9, 0x10);
        temp_r28 = PORT_F(S32, temp_r9, 0x14);
        fn_802AB564(arg0, 3, arg2);
        fn_802AB564(arg0, 3, arg3);
        fn_802AB564(arg0, 3, arg4);
        fn_802A5998(arg0, 3, arg1);
        fn_802A5A0C(arg0, 3, 1);
        PORT_F(S32, PORT_F(GP(void), arg0, 0xFC), 0xC) = temp_r30;
        PORT_F(S32, PORT_F(GP(void), arg0, 0xFC), 0x10) = temp_r29;
        PORT_F(S32, PORT_F(GP(void), arg0, 0xFC), 0x14) = temp_r28;
        temp_r3 = fn_802AB650(arg0, 3);
        switch (temp_r3) {
        case -1:
            break;
        case -2:
            PORT_F(S32, PORT_F(GP(void), arg0, 0xFC), 0x10) = temp_r24;
            break;
        default:
            temp_r9_2 = PORT_F(GP(void), arg0, 0xFC);
            PORT_F(S8, temp_r9_2, 9) = -1;
            PORT_F(S8, temp_r9_2, 8) = -1;
            fn_802A5998(arg0, 3, temp_r3);
            break;
        }
    }
}
}
