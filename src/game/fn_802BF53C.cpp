// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
char * fn_802C15D8(char *, unsigned int);
unsigned short fn_802B8728(void);
unsigned short fn_802B871C(void);
unsigned short fn_802B874C(void);
extern GP(char) lbl_804058EC;

int fn_802BF53C(int arg0, int arg1) {
    char *temp_r9;
    int var_r31;
    int var_r3;
    char *temp_r30;
    char *temp_r3;
    char *var_r0;
    char *var_r3_2;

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
        var_r3_2 = 0;
    } else {
        temp_r9 = PORT_F(GP(char), temp_r3, 4);
        if (temp_r9 == 0) {
            var_r0 = 0;
        } else {
            var_r0 = temp_r9 + ((var_r31 - PORT_F(U16, temp_r3, 0)) * 0xA8);
        }
        var_r3_2 = var_r0;
    }
    var_r3 = 1;
    if ((PORT_F(U16, var_r3_2, 0xA0) & arg1) == 0) {
        var_r3 = 0;
    }
    return var_r3;
}
}
