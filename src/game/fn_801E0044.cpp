// ppcdiff-run: PPC_POKE=a1+0xc8=0x81000000,0x8100003c=0,0x81000034=0 PPC_RETFSEQ=fn_802AB6B8=0.0/0.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x81000000,0x8100003c=0,0x81000034=0 PPC_RETFSEQ=fn_802AB6B8=0.0/1.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x81000000,0x8100003c=0,0x81000034=0 PPC_RETFSEQ=fn_802AB6B8=0.0/-1.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x81000000,0x8100003c=0,0x81000034=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=2.0/-1.0
#include "port/types.h"
extern "C" {
extern F32 lbl_8037CA28[], lbl_8037CA2C[];
extern F32 lbl_80406F68;   // pi
float fn_802AB6B8(void* o, int ch);
float fn_8018C24C(float x, float z);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the heading from the owner's block position (+0x3c, +0x34) to the channel point (first = z, second = x).
extern "C" void fn_801E0044(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    float z = a - PORT_F(F32, g, 0x3c);
    float x = b - PORT_F(F32, g, 0x34);
    float k = lbl_8037CA28[0];
    float r;
    if (z == k) {
        if (x == k) r = k;
        else if (x <= k) r = -lbl_80406F68 * lbl_8037CA2C[0];
        else r = lbl_80406F68 * lbl_8037CA2C[0];
    } else {
        r = fn_8018C24C(x, z);
    }
    fn_802AB5A4(o, ch, r);
}
