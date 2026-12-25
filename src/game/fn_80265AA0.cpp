// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
char * strncpy(char *, char *, unsigned int);
extern S32 lbl_803823D0[];

char *EnvSoundSource__Construct(char *arg0, char *arg1) {
    PORT_F(GP(S32), arg0, 0x28) = lbl_803823D0;
    strncpy(arg0, arg1, 0x1FU);
    PORT_F(char, arg0, 0x1F) = 0;
    PORT_F(S32, arg0, 0x20) = 0;
    PORT_F(S32, arg0, 0x24) = 1;
    return arg0;
}
}
