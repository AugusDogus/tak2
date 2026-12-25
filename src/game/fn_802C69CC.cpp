// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" void UiAnimator__Reset(void *arg0) {
    void *p = PORT_F(GP(void), arg0, 44);
    ((void (*)(void*))PORT_F(GP(void), p, 132))((char*)arg0 + PORT_F(S16, p, 128));
    PORT_F(S8, arg0, 16) = 4;
    PORT_F(S8, arg0, 18) = 0;
    PORT_F(S8, arg0, 19) = 0;
    PORT_F(S32, arg0, 20) = 0;
    PORT_F(S32, arg0, 24) = 0;
    PORT_F(S32, arg0, 32) = 0;
    PORT_F(S32, arg0, 36) = 0;
    PORT_F(S32, arg0, 40) = 0;
}
