// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int SfxPlayer__GetVoice(int, char *);
int SoundGroup__StartVoice(int, int);
int SfxPlayer__StartVoice(int arg0, char *arg1) {
    int temp_r29;
    int temp_r3;
    char *temp_r11;
    char *temp_r30;
    char *temp_r30_2;
    char *temp_r9;

    temp_r3 = SfxPlayer__GetVoice(arg0, arg1);
    if ((temp_r3 == 0) || (SoundGroup__StartVoice(PORT_F(S32, arg0, 0x24), temp_r3) == 0)) {
        return 0;
    }
    temp_r11 = PORT_F(GP(char), arg0, 0x20);
    temp_r30 = PORT_F(GP(char), temp_r3, 0x54);
    temp_r9 = PORT_F(GP(char), temp_r11, 0x60);
    temp_r30_2 = temp_r30 + 0x28;
    temp_r29 = temp_r3 + PORT_F(S16, temp_r30, 0x28);
    PORT_FNAT(int, (int, int), temp_r30_2, 4)(temp_r29, PORT_FNAT(int, (char *), temp_r9, 0x4C)(temp_r11 + PORT_F(S16, temp_r9, 0x48)));
    return 1;
}
}
