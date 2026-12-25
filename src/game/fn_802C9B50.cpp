// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_802D68E0(char *);
void fn_802C7814(char *, int);
typedef struct { S32 a; S32 b; } Pair;
void fn_802C77CC(int, Pair *);
void fn_802C7780(int, Pair *, int);
void fn_802C7844(int);
extern GP(char) lbl_80405928;

void fn_802C9B50(char *arg0) {
    Pair args;
    int recv;
    int carg;
    int temp_r3;
    int temp_r3_2;
    char *temp_r3_3;

    temp_r3 = PORT_F(S32, arg0, 0x98);
    lbl_80405928 = arg0;
    if (temp_r3 != 0) {
        if ((short) PORT_F(S16, arg0, 0xB2) != 0) {
            args = *(Pair *)((char *)arg0 + 0xB0);
            fn_802C77CC(temp_r3, &args);
        }
        if ((short) PORT_F(S16, arg0, 0xAA) != 0) {
            args = *(Pair *)((char *)arg0 + 0xA8);
            recv = PORT_F(S32, arg0, 0x98);
            carg = PORT_F(S32, arg0, 0x9C);
            fn_802C7780(recv, &args, carg);
        }
    } else {
        temp_r3_2 = PORT_F(S32, arg0, 0xA4);
        if (temp_r3_2 != 0) {
            fn_802C7844(temp_r3_2);
        }
        temp_r3_3 = PORT_F(GP(char), arg0, 0xA0);
        if (temp_r3_3 != 0) {
            fn_802C7814(temp_r3_3, PORT_F(S32, arg0, 0x9C));
        }
        if (PORT_F(GP(void), arg0, 0xB8) != 0) {
            PORT_FNAT(int, (int, int), arg0, 0xB8)(PORT_F(S32, arg0, 0xBC), PORT_F(S32, arg0, 0x9C));
        }
    }
    fn_802D68E0(arg0 + 0x78);
    if ((char *) lbl_80405928 == arg0) {
        lbl_80405928 = 0;
    }
}
}
