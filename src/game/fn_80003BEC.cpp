// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
// Bilinear sample of a float height grid: w = row stride, res = cells per unit, data at +0x14.
extern "C" float Bilinear__SampleFloatGrid(void *arg0, int arg7, float farg0, float farg1) {
    float temp_f0;
    float temp_f11;
    float temp_f11_2;
    float temp_f13;
    float temp_f2;
    float temp_f2_2;
    float temp_f9;
    float s_d;
    float s_c;
    float s_b;
    float s_a;
    int temp_r10;
    int temp_r11;
    int temp_r11_2;
    int temp_r28;
    int temp_r30;
    int temp_r7;
    int temp_r8;
    temp_r28 = PORT_F(S32, arg0, 0);
    temp_r30 = PORT_F(S32, arg0, 0x14);
    temp_f13 = (float) PORT_F(S32, arg0, 4);
    temp_f11_2 = farg0 * temp_f13;
    temp_f2_2 = farg1 * temp_f13;
    temp_r8 = (int) temp_f11_2;
    temp_r7 = temp_r8 + 1;
    temp_r11_2 = (int) temp_f2_2;
    temp_r10 = temp_r11_2 * temp_r28;
    temp_r11 = (temp_r11_2 + 1) * temp_r28;
    temp_f11 = temp_f11_2 - (float) temp_r8;
    temp_f2 = temp_f2_2 - (float) temp_r11_2;
    s_d = *(F32*) (((temp_r7 + temp_r10) * 4) + temp_r30);
    s_c = *(F32*) (((temp_r8 + temp_r10) * 4) + temp_r30);
    s_b = *(F32*) (((temp_r7 + temp_r11) * 4) + temp_r30);
    s_a = *(F32*) (((temp_r8 + temp_r11) * 4) + temp_r30);
    temp_f0 = 1.0f - temp_f2;
    temp_f9 = 1.0f - temp_f11;
    return (s_a * (temp_f9 * temp_f2)) + ((s_b * (temp_f11 * temp_f2)) + ((s_c * (temp_f9 * temp_f0)) + (s_d * (temp_f11 * temp_f0))));
}
