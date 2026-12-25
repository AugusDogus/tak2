// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000254=0x83000000,0x81000238=0x84000000,0x81000000=0x82000000,0x81000004=0x82000100,0x8100000c=2,0x8200007c=0,0x82000080=0x82000100,0x8200017c=0x82000000,0x82000180=0 PPC_AFTER=fn_802EFF8C:0x81000254+0=0;fn_802EEF74#1:0x81000238+0=0x84000100;fn_802EEF74#2:0x81000238+0=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000254=0,0x81000238=0,0x81000000=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000254=0,0x81000238=0,0x81000000=0
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_802EFF8C(void *arg0, void *arg1);
void fn_802EEF74(void *arg0, void *arg1);
void fn_801BB9E0(void *arg0);

void fn_802EE728(void *arg0) {
    void *temp_r11;
    void *temp_r4;

    while ((temp_r4 = PORT_F(GP(void), arg0, 596)) != 0) {
        fn_802EFF8C(arg0, temp_r4);
    }
    while ((temp_r4 = PORT_F(GP(void), arg0, 568)) != 0) {
        fn_802EEF74(arg0, temp_r4);
    }
    temp_r11 = PORT_F(GP(void), arg0, 0);
    PORT_F(S32, arg0, 564) = 0;
    if (temp_r11 != 0) {
        do {
            if (PORT_F(GP(void), arg0, 0) == temp_r11) {
                PORT_F(GP(void), arg0, 0) = PORT_F(GP(void), temp_r11, 128);
            } else {
                void *temp_r9 = PORT_F(GP(void), temp_r11, 124);
                PORT_F(GP(void), temp_r9, 128) = PORT_F(GP(void), temp_r11, 128);
            }
            if (PORT_F(GP(void), arg0, 4) == temp_r11) {
                PORT_F(GP(void), arg0, 4) = PORT_F(GP(void), temp_r11, 124);
            } else {
                void *temp_r9_2 = PORT_F(GP(void), temp_r11, 128);
                PORT_F(GP(void), temp_r9_2, 124) = PORT_F(GP(void), temp_r11, 124);
            }
            PORT_F(S32, temp_r11, 124) = 0;
            PORT_F(S32, temp_r11, 128) = 0;
            PORT_F(S32, arg0, 12) = PORT_F(S32, arg0, 12) - 1;
            fn_801BB9E0(temp_r11);
            temp_r11 = PORT_F(GP(void), arg0, 0);
        } while (temp_r11 != 0);
    }
    PORT_F(S32, arg0, 16) = 0;
}
}
