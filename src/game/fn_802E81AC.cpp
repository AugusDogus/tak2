// ppcdiff-run: PPC_RET=fn_801CB364=0x81000000,fn_801BA0CC=0x82000000 PPC_POKE=a1+0=0,a1+4=0
// ppcdiff-run: PPC_RET=fn_801CB364=0x81000000,fn_801BA0CC=0x82000000 PPC_POKE=a1+0=0x83000000,a1+4=0x83000000
// ppcdiff-run: PPC_RET=fn_801CB364=0x81000000,fn_801BA0CC=0
// ppcdiff-run: PPC_RET=fn_801CB364=0
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801BA0CC=0 PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void *fn_801BA0CC(unsigned int, unsigned int);
void *fn_801CB364(int, int, int, int);
typedef struct { S32 f0; S32 f1; } Pair8;
}
extern "C" void *fn_802E81AC(void *arg0, int arg1, int arg2) {
    void *dbl;
    void *n;
    void *head;
    dbl = fn_801CB364(arg1, arg2, 0, 0);
    n = 0;
    if (dbl == 0) {
        return n;
    }
    n = fn_801BA0CC(16, 8);
    if (n == 0) {
        return 0;
    }
    *(Pair8*)n = *(Pair8*)dbl;
    head = PORT_F(GP(void), arg0, 0);
    if (head == 0) {
        PORT_F(GP(void), arg0, 4) = n;
        PORT_F(GP(void), arg0, 0) = n;
        ((GP(void)*)n)[3] = head;
        ((GP(void)*)n)[2] = head;
    } else {
        ((GP(void)*)n)[3] = 0;
        ((GP(void)*)n)[2] = PORT_F(GP(void), arg0, 4);
        ((GP(void)*)(PORT_F(GP(void), arg0, 4)))[3] = n;
        PORT_F(GP(void), arg0, 4) = n;
    }
    PORT_F(S32, arg0, 12) += 1;
    return n;
}
