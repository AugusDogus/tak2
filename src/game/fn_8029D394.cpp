// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
extern GP(void) lbl_803D6D2C[];
extern S32 lbl_803D6D20[];
extern GP(void) lbl_803D6D1C[];
extern S32 lbl_803D6D40[];
void ShadowMgr__ReleaseLightSlot(void*, int);
void fn_801BBAB8(void*, int);
void SList__LinkArray(void*, void*, int, int);
}
extern "C" void ShadowMgr__Reset(void) {
    void *p;
    void *b;
    int i;
    int nn;
    p = lbl_803D6D2C[0];
    while (p != 0) {
        for (i = 0; i < PORT_F(S32, p, 24); i++) {
            ShadowMgr__ReleaseLightSlot(p, i);
        }
        p = PORT_F(GP(void), p, 0);
    }
    fn_801BBAB8(lbl_803D6D20, 0);
    b = lbl_803D6D1C;
    nn = 152;
    SList__LinkArray(lbl_803D6D20, lbl_803D6D1C[0], PORT_F(S32, b, 32), nn);
    fn_801BBAB8((void*)((char*)b + 16), 0);
    p = PORT_F(GP(void), b, 4);
    while (p != 0) {
        PORT_F(S32, p, 144) = 0;
        p = PORT_F(GP(void), p, 0);
    }
    lbl_803D6D40[0] = 1;
}
