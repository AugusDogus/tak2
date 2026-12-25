// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_802AFE64(int);
}
extern "C" int fn_802B0228(void *arg0) {
    void *a = arg0;
    unsigned int len;
    if (((a != 0) && (PORT_F(S32, a, 0xC) == 0)) || (((PORT_F(S32, a, 8) & 0x802) == 0) && ((len = fn_802AFE64(PORT_F(S32, a, 0xC))), (unsigned short)PORT_F(U16, a, 0) >= len))) {
        return 1;
    }
    return 0;
}
