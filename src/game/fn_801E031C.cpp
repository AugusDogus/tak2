// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000c8=0x92100000 PPC_RETFSEQ=fn_802AB6B8=0.0/2.0/3.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000c8=0x92100000,0x9210003c=0x40000000,0x92100034=0x40400000 PPC_RETFSEQ=fn_802AB6B8=1.5/2.0/3.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000c8=0x92100000,0x9210003c=0x40a00000,0x92100034=0x40e00000 PPC_RETFSEQ=fn_802AB6B8=1.5/2.0/3.0
#include "port/types.h"
extern "C" {
extern F32 lbl_8037CA48[];
float fn_802AB6B8(void* o, int ch);
float fn_8018CF54(float x);
void fn_802AB5A4(void* o, int ch, float v);
}
// Moves a distance a from the channel point (b, c) towards the owner's block position (+0x3c, +0x34) and pushes the result (b, c unchanged when a is 0).
extern "C" void fn_801E031C(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    float c = fn_802AB6B8(o, ch);
    float k = 0.0f;
    if (a == k) {
        fn_802AB5A4(o, ch, c);
        fn_802AB5A4(o, ch, b);
    } else {
        char* g = PORT_F(char*, o, 0xc8);
        float dz = PORT_F(F32, g, 0x3c) - b;
        float dx = PORT_F(F32, g, 0x34) - c;
        float len = fn_8018CF54(dx * dx + dz * dz);
        if (len == k) {
            dz = a;
            len = dz;
        }
        float t = a / len;
        dz *= t;
        fn_802AB5A4(o, ch, dx * t + c);
        fn_802AB5A4(o, ch, b + dz);
    }
}
