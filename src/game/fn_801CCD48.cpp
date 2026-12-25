// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200014c=0x92100000,0x92100014=7,0x92100018=9,0x92000158=0x92300000,0x92000144=0 PPC_RET=fn_801B914C=1 PPC_AFTER=fn_801B914C:a5+0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200014c=0x92100000,0x92100014=7,0x92100018=9,0x92000158=0x92300000,0x92000144=0x92200000,0x92000148=0x92200000 PPC_RET=fn_801B914C=1 PPC_AFTER=fn_801B914C:a5+0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200014c=0x92100000,0x92100014=7,0x92100018=9,0x92000158=0x92300000 PPC_RET=fn_801B914C=1 PPC_AFTER=fn_801B914C:a5+0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200014c=0x92100000,0x92100014=7,0x92100018=9,0x92000158=0x92300000 PPC_RET=fn_801B914C=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200014c=0
// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_801B914C(char *, int, char *, char *, char **);
int fn_801B9050(char *, char *, int, char *);
int fn_801B91B0(char *, int);
void fn_801CCE2C(char *);
void fn_801CCD48(char *arg0) {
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
                fn_801B9050(PORT_F(GP(char), arg0, 0x164), PORT_F(GP(char), temp_r9, 0x14), PORT_F(S32, temp_r9, 0x18), 0);
                return;
            }
            fn_801B91B0(PORT_F(GP(char), arg0, 0x164), 0);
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
