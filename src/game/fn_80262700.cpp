// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void MIXSetPan(int, int);
extern F32 lbl_804057A0;

int SoundChannel__SetPan(void *arg0, float farg0) {
    int h;
    PORT_F(F32, arg0, 4) = farg0;
    h = PORT_F(S32, PORT_F(GP(void), arg0, 0x1C), 8);
    if (h != 0) {
        MIXSetPan(h, (int) ((farg0 * lbl_804057A0 * 64.0f) + 64.0f));
    }
    return 1;
}
}
