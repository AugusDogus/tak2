// ppcdiff-run: PPC_RET=fn_8025E998=0xffffffff,fn_8025EA2C=2 PPC_POKE=a1+8=0x81000000
// ppcdiff-run: PPC_RET=fn_8025E998=0xffffffff,fn_8025EA2C=0xffffffff PPC_POKE=a1+8=0x81000000
// ppcdiff-run: PPC_RET=fn_8025E998=1 PPC_POKE=a1+8=0x81000000
// ppcdiff-run: PPC_POKE=a1+8=0
// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_8025EA2C(char *, char *);
int fn_8025E998(char *, char *);
int fn_8025EAC0(char *, int);

unsigned int fn_8025EC08(char *arg0, char *arg1) {
    int temp_r3;
    int var_r3;

    var_r3 = 0;
    if ((char *) PORT_F(GP(char), arg0, 8) == 0) {
        return var_r3;
    } else {
        temp_r3 = fn_8025E998(arg0, arg1);
        if (temp_r3 >= 0) {
            return fn_8025EAC0(arg0, PORT_F(S32, PORT_F(GP(char), arg0, 8), 0x1C) + (temp_r3 * 0x14));
        }
        temp_r3 = fn_8025EA2C(arg0, arg1);
        if (temp_r3 >= 0) {
            var_r3 = PORT_F(S32, PORT_F(GP(char), arg0, 8), 0x18) + (temp_r3 * 0x14);

            return var_r3;
        } else {
            return 0;
        }
    }
}
}
