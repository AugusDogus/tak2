#include "port/types.h"
// Push a value into a 3-tap history.
extern "C" void fn_80054954(F32* f, float v) {
    f[2] = f[1];
    f[1] = f[0];
    f[0] = v;
}
