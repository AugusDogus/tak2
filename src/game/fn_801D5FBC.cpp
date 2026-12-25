// ppcdiff-run: PPC_RET=fn_802AB650=0 PPC_ARGS=a3=1
// ppcdiff-run: PPC_RET=fn_802AB650=0 PPC_ARGS=a3=0
// ppcdiff-run: PPC_RET=fn_802AB650=0xffffffff
// ppcdiff-run: PPC_RET=fn_802AB650=7
// ppcdiff-run: PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void * fn_8020C470(void *);
void * fn_802AB650(void *, void *);
void *fn_801D5FBC(void *arg0, void *arg1, int arg2) {
    void *var_r3;

    var_r3 = fn_802AB650(arg0, arg1);
    if ((arg2 != 0) && (var_r3 == 0)) {
        return 0;
    }
    if (var_r3 == (void *)-1) {
        var_r3 = fn_8020C470(arg0);
    }
    return var_r3;
}
}
