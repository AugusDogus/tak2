// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" int fn_80264B68(void *arg0) {
    if ((int) PORT_F(S32, arg0, 0x28) != 0) {
        return 0;
    } else {
        PORT_F(S32, arg0, 0x28) = 1;
        return 1;
    }
}
