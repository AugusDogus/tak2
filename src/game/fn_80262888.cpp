// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int AXSetVoiceSrcRatio(int, float);
extern F32 lbl_80405790;
}
// Stores the value (+0xc) and sets the handle's rate to value / scale; returns 1.
extern "C" int SoundChannel__SetSampleRate(void *arg0, int arg1) {
    int temp_r3;
    PORT_F(S32, arg0, 0xC) = arg1;
    temp_r3 = PORT_F(S32, PORT_F(GP(void), arg0, 0x1C), 8);
    if (temp_r3 != 0) {
        AXSetVoiceSrcRatio(temp_r3, (float) (double) arg1 / lbl_80405790);
    }
    return 1;
}
