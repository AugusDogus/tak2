// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" int BaseMenu__ConsumeActivation(void *arg0) {
    int n = PORT_F(S32, arg0, 20);
    if (n <= 0) {
        return 0;
    }
    PORT_F(S32, arg0, 20) = n - 1;
    return 1;
}
