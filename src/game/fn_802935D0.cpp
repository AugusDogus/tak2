// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010007,0x81000114=0x12345678 PPC_RET=fn_8029370C=0
// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010007 PPC_RET=fn_8029370C=1
// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010008
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_8029370C(unsigned int);
void fn_802937D8(char*);
extern GP(char) lbl_803D66E4[];

int fn_802935D0(unsigned int id) {
    int off = (id >> 16) * 0x110;
    int cur = PORT_F(S32, lbl_803D66E4[0] + off, 0);
    char* e = lbl_803D66E4[0] + off;
    if (cur != (int)id) {
        return 0;
    }
    if (fn_8029370C(cur) != 0) {
        return 0;
    }
    PORT_F(S32, e, 4) = PORT_F(S32, e, 4) | 0x40;
    fn_802937D8(e);
    return 1;
}
}
