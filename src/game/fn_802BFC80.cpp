// ppcdiff-run: PPC_RET=fn_802C15D8=0
// ppcdiff-run: PPC_ARGS=a1=5 PPC_RET=fn_802B874C=1,fn_802B8728=5,fn_802B871C=6,fn_802C15D8=0x81000000 PPC_POKE=0x81000000=0x00010000,0x81000004=0x82000000
// ppcdiff-run: PPC_ARGS=a1=5 PPC_RET=fn_802B874C=1,fn_802B8728=4,fn_802C15D8=0x81000000 PPC_POKE=0x81000000=0x00010000,0x81000004=0
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
unsigned short fn_802B874C(void);
unsigned short fn_802B871C(void);
unsigned short fn_802B8728(void);
char * fn_802C15D8(char *, unsigned int);
extern GP(char) lbl_804058EC;

int fn_802BFC80(int arg0) {
    char *temp_r9;
    int var_r31;
    char *temp_r30;
    char *temp_r3;
    char *var_r0;
    char *var_r3;

    var_r31 = arg0;
    temp_r30 = lbl_804058EC;
    if (fn_802B874C() != 0) {
        fn_802B871C();
        if (var_r31 == fn_802B8728()) {
            var_r31 = fn_802B871C();
        }
    }
    temp_r3 = fn_802C15D8(temp_r30, (unsigned int) var_r31);
    if (temp_r3 == 0) {
        var_r3 = 0;
    } else {
        temp_r9 = PORT_F(GP(char), temp_r3, 4);
        if (temp_r9 == 0) {
            var_r0 = 0;
        } else {
            var_r0 = temp_r9 + ((var_r31 - PORT_F(U16, temp_r3, 0)) * 0xA8);
        }
        var_r3 = var_r0;
    }
    return PORT_F(S32, var_r3, 8);
}
}
