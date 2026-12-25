// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" void *Render__Construct(void *arg0) {
    void *a = arg0;
    S32 *p;
    PORT_F(S32, a, 4) = 0;
    p = (S32*)((char*)a + 16);
    PORT_F(S32, a, 0) = 0;
    PORT_F(S32, a, 8) = 0;
    PORT_F(S32, a, 12) = 0;
    PORT_F(S32, p, 4) = 0;
    PORT_F(S32, a, 16) = 0;
    PORT_F(S32, p, 8) = 0;
    PORT_F(S32, p, 12) = 0;
    return arg0;
}
