// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_801B914C(char *, int, char *, char *, char **);
int FileHandle__Read(char *, char *, int, char *);
int FileHandle__Close(char *, int);
void fn_801CCE2C(char *);
void PartitionMgr__ServiceFileRead(char *arg0) {
    char *sp8;
    char *sp8_out;
    char *temp_r10;
    char *temp_r11;
    char *temp_r9;
    if (PORT_F(GP(char), arg0, 0x158) != 0) {
        if (fn_801B914C(PORT_F(GP(char), arg0, 0x164), 0, 0, 0, &sp8_out) == 0) {
            return;
        }
        {
            sp8 = sp8_out;
            if (sp8 != 0) {
                temp_r9 = PORT_F(GP(char), arg0, 0x158);
                FileHandle__Read(PORT_F(GP(char), arg0, 0x164), PORT_F(GP(char), temp_r9, 0x14), PORT_F(S32, temp_r9, 0x18), 0);
                return;
            }
            FileHandle__Close(PORT_F(GP(char), arg0, 0x164), 0);
            temp_r10 = arg0 + 0x144;
            temp_r11 = PORT_F(GP(char), arg0, 0x158);
            if ((char *) PORT_F(GP(char), arg0, 0x144) == 0) {
                PORT_F(GP(char), temp_r10, 4) = temp_r11;
                PORT_F(GP(char), arg0, 0x144) = temp_r11;
                PORT_F(GP(char), temp_r11, 4) = sp8;
                PORT_F(GP(char), temp_r11, 0) = sp8;
            } else {
                PORT_F(GP(char), temp_r11, 4) = sp8;
                PORT_F(GP(char), temp_r11, 0) = (char *) PORT_F(GP(char), temp_r10, 4);
                PORT_F(GP(char), PORT_F(GP(char), temp_r10, 4), 4) = temp_r11;
                PORT_F(GP(char), temp_r10, 4) = temp_r11;
            }
            PORT_F(S32, temp_r10, 0xC) = (int) (PORT_F(S32, temp_r10, 0xC) + 1);
            PORT_F(GP(char), arg0, 0x158) = 0;
        }
    }
    fn_801CCE2C(arg0);
}
}
