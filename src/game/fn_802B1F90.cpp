// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float fn_802B20FC(float, float, float);

int Gfx__PackColorFromFloats(void *arg0) {
    float temp_f31;
    unsigned char temp_r28;
    unsigned char temp_r29;
    unsigned char temp_r30;

    temp_f31 = 255.0f;
    temp_r28 = (unsigned char) (int) fn_802B20FC(PORT_F(F32, arg0, 0) * temp_f31, 0.0f, temp_f31);
    temp_r29 = (unsigned char) (int) fn_802B20FC(PORT_F(F32, arg0, 4) * temp_f31, 0.0f, temp_f31);
    temp_r30 = (unsigned char) (int) fn_802B20FC(PORT_F(F32, arg0, 8) * temp_f31, 0.0f, temp_f31);
    return ((int) fn_802B20FC(PORT_F(F32, arg0, 0xC) * temp_f31, 0.0f, temp_f31) << 0x18) | (temp_r30 << 0x10) | (temp_r29 << 8) | temp_r28;
}
}
