// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" int Sfx2DPlayer__Activate(void *arg0) {
    if ((int) PORT_F(S32, arg0, 0x28) != 0) {
        return 0;
    } else {
        PORT_F(S32, arg0, 0x28) = 1;
        return 1;
    }
}
