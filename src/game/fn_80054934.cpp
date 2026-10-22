#include "port/types.h"
extern "C" const F32 lbl_8034F4DC[];

// Reset a 3-tap filter.
extern "C" void fn_80054934(F32* f) {
    for (int i = 0; i < 3; i++) *f++ = lbl_8034F4DC[0];
}
