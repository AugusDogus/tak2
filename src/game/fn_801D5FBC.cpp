// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void * fn_8020C470(void *);
void * ts_PopInt(void *, void *);
void *ts_PopActor(void *arg0, void *arg1, int arg2) {
    void *var_r3;

    var_r3 = ts_PopInt(arg0, arg1);
    if ((arg2 != 0) && (var_r3 == 0)) {
        return 0;
    }
    if (var_r3 == (void *)-1) {
        var_r3 = fn_8020C470(arg0);
    }
    return var_r3;
}
}
