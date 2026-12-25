// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int SoundBank__FindAliasIndex(char *, char *);
int SoundBank__FindSoundIndex(char *, char *);
int SoundBank__ResolveEntry(char *, int);

unsigned int SoundBank__FindSound(char *arg0, char *arg1) {
    int temp_r3;
    int var_r3;

    var_r3 = 0;
    if ((char *) PORT_F(GP(char), arg0, 8) == 0) {
        return var_r3;
    } else {
        temp_r3 = SoundBank__FindSoundIndex(arg0, arg1);
        if (temp_r3 >= 0) {
            return SoundBank__ResolveEntry(arg0, PORT_F(S32, PORT_F(GP(char), arg0, 8), 0x1C) + (temp_r3 * 0x14));
        }
        temp_r3 = SoundBank__FindAliasIndex(arg0, arg1);
        if (temp_r3 >= 0) {
            var_r3 = PORT_F(S32, PORT_F(GP(char), arg0, 8), 0x18) + (temp_r3 * 0x14);

            return var_r3;
        } else {
            return 0;
        }
    }
}
}
