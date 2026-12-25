// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int BoneChain__ClampJointAngles(char *arg0, char *arg1, char *arg2) {
    float temp_f0;
    float temp_f0_2;
    float temp_f13;
    float temp_f13_2;
    float temp_f13_3;
    float temp_f13_4;
    char *temp_r4;
    char *temp_r9;

    temp_f13 = PORT_F(F32, arg1, 0xDC);
    temp_r9 = arg1 + 0xDC;
    if (!(temp_f13 <= PORT_F(F32, arg2, 0))) {
        PORT_F(F32, arg2, 0) = temp_f13;
    }
    temp_r4 = arg1 + 0xD0;
    temp_f13_2 = -PORT_F(F32, arg1, 0xD0);
    if (!(temp_f13_2 <= PORT_F(F32, arg2, 0))) {
        PORT_F(F32, arg2, 0) = temp_f13_2;
    }
    temp_f13_3 = PORT_F(F32, temp_r9, 4);
    if (!(temp_f13_3 <= PORT_F(F32, arg2, 4))) {
        PORT_F(F32, arg2, 4) = temp_f13_3;
    }
    temp_f0 = -PORT_F(F32, temp_r4, 4);
    if (!(temp_f0 <= PORT_F(F32, arg2, 4))) {
        PORT_F(F32, arg2, 4) = temp_f0;
    }
    temp_f13_4 = PORT_F(F32, temp_r9, 8);
    if (!(temp_f13_4 <= PORT_F(F32, arg2, 8))) {
        PORT_F(F32, arg2, 8) = temp_f13_4;
    }
    temp_f0_2 = -PORT_F(F32, temp_r4, 8);
    if (!(temp_f0_2 <= PORT_F(F32, arg2, 8))) {
        PORT_F(F32, arg2, 8) = temp_f0_2;
    }
}
}
