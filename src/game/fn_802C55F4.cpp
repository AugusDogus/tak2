// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_802C55F4(void *arg0, void *arg1) {
    int i;

    for (i = 0; i < PORT_F(S32, arg0, 4); i++) {
        if (PORT_F(GP(GP(void)), arg0, 0)[i] == 0) {
            PORT_F(GP(GP(void)), arg0, 0)[i] = arg1;
            return;
        }
    }
}
}
