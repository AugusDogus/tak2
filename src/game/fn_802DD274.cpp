// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
char * fn_801BB8D8(unsigned int);
void fn_802DD32C(char *, int);
void fn_802DD274(char *arg0, int arg1, float farg0, float farg1) {
    char *temp_r0;
    char *temp_r10;
    char *temp_r3;

    if (arg1 != 0) {
        fn_802DD32C(arg0, arg1);
        temp_r3 = fn_801BB8D8(0x14U);
        if (temp_r3 != 0) {
            PORT_F(S32, temp_r3, 0) = arg1;
            temp_r10 = arg0 + 0x14;
            PORT_F(F32, temp_r3, 4) = farg0;
            PORT_F(F32, temp_r3, 8) = farg1;
            temp_r0 = PORT_F(GP(char), arg0, 0x14);
            if (temp_r0 == 0) {
                PORT_F(GP(char), temp_r10, 4) = temp_r3;
                PORT_F(GP(char), arg0, 0x14) = temp_r3;
                PORT_F(GP(char), temp_r3, 0x10) = temp_r0;
                PORT_F(GP(char), temp_r3, 0xC) = temp_r0;
            } else {
                PORT_F(GP(char), temp_r3, 0x10) = 0;
                PORT_F(GP(char), temp_r3, 0xC) = (char *) PORT_F(GP(char), temp_r10, 4);
                PORT_F(GP(char), PORT_F(GP(char), temp_r10, 4), 0x10) = temp_r3;
                PORT_F(GP(char), temp_r10, 4) = temp_r3;
            }
            PORT_F(S32, temp_r10, 0xC) = (int) (PORT_F(S32, temp_r10, 0xC) + 1);
        }
    }
}
}
