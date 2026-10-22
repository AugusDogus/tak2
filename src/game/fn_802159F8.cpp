#include "port/types.h"
extern "C" {
extern F32 lbl_8037F064[], lbl_8037F068[];
void fn_801C99B4(void* a, void* b, void* c, void* d, int e, int f, float t);
}
// Finds the first key above the scaled time (+0xc * f) and interpolates the segment ending there.
extern "C" void fn_802159F8(char* o, int a, int b, float f)
{
    float t = PORT_F(F32, o, 0xc) * f;
    for (int i = 0; i < PORT_F(S32, o, 4); i++) {
        float v = PORT_F(F32 *, o, 8)[i];
        if (v > t) {
            float p = PORT_F(F32 *, o, 8)[i - 1];
            float d = v - p;
            float r;
            if (__builtin_fabsf(d) < lbl_8037F064[0]) r = lbl_8037F068[0];
            else r = (t - p) / d;
            char* base = PORT_F(char*, o, 0);
            fn_801C99B4(base + i * 0x24 + 0x24, base + i * 0x24 + 0x30, base + i * 0x24 + 0x3c, base + i * 0x24 + 0x48, a, b, r);
            break;
        }
    }
}
