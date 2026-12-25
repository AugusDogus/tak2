#include "port/types.h"
extern "C" void Math__SinCosTaylor(void*, float x, F32* a, F32* b) {
    float s = x * x;
    *a = ((s * 0.008333330042660236f + -0.16666699945926666f) * s + 1.0f) * x;
    *b = (s * 0.041666701436042786f + -0.5f) * s + 1.0f;
}
