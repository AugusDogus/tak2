// ppcdiff-run: PPC_ARGS=f1=0.0,f2=2.5,a2=4
// ppcdiff-run: PPC_ARGS=f1=1.5,f2=0.0,a2=5
// ppcdiff-run: PPC_ARGS=f1=1.5,f2=2.5,a2=4
// ppcdiff-run: PPC_ARGS=f1=1.5,f2=2.5,a2=6
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_802EA668(char *, float, int);

void fn_8002E950(char *arg0, int arg1, float farg0, float farg1) {
    int var_r4;

    var_r4 = arg1;
    if ((farg0 == 0.0f) || (farg1 == 0.0f)) {
        var_r4 = 0;
    }
    PORT_F(F32, arg0, 8) = farg1;
    PORT_F(S32, arg0, 0) = var_r4;
    PORT_F(F32, arg0, 4) = farg0;
    if ((unsigned int) (var_r4 - 4) <= 1U) {
        fn_802EA668(arg0 + 0xC, farg0, 0x80);
    }
}
}
