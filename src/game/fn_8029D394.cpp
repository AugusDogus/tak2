// ppcdiff-run: PPC_POKE=0x803D6D2C=0x81000000,0x81000000=0x81000100,0x81000018=2,0x81000100=0,0x81000118=0,0x803D6D20=0x82000000,0x82000000=0x82000100,0x82000100=0
// ppcdiff-run: PPC_POKE=0x803D6D2C=0,0x803D6D20=0 PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
extern GP(void) lbl_803D6D2C[];
extern S32 lbl_803D6D20[];
extern GP(void) lbl_803D6D1C[];
extern S32 lbl_803D6D40[];
void fn_8029E934(void*, int);
void fn_801BBAB8(void*, int);
void fn_801BBACC(void*, void*, int, int);
}
extern "C" void fn_8029D394(void) {
    void *p;
    void *b;
    int i;
    int nn;
    p = lbl_803D6D2C[0];
    while (p != 0) {
        for (i = 0; i < PORT_F(S32, p, 24); i++) {
            fn_8029E934(p, i);
        }
        p = PORT_F(GP(void), p, 0);
    }
    fn_801BBAB8(lbl_803D6D20, 0);
    b = lbl_803D6D1C;
    nn = 152;
    fn_801BBACC(lbl_803D6D20, lbl_803D6D1C[0], PORT_F(S32, b, 32), nn);
    fn_801BBAB8((void*)((char*)b + 16), 0);
    p = PORT_F(GP(void), b, 4);
    while (p != 0) {
        PORT_F(S32, p, 144) = 0;
        p = PORT_F(GP(void), p, 0);
    }
    lbl_803D6D40[0] = 1;
}
