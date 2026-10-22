// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETFSEQ=fn_802AB6B8=2.0/1.0/2.0/1.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETFSEQ=fn_802AB6B8=2.0/1.0/2.0/3.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETFSEQ=fn_802AB6B8=2.0/3.0/2.0/1.0
#include "port/types.h"
extern "C" {
extern F32 lbl_8037CA40[], lbl_8037CA44[];
extern F32 lbl_80406F68;   // pi
float fn_802AB6B8(void* o, int ch);
float fn_8018C24C(float x, float z);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the heading from the channel point (c, d) to the channel point (a, b) (z = a - c, x = b - d).
extern "C" void fn_801E023C(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    float c = fn_802AB6B8(o, ch);
    float d = fn_802AB6B8(o, ch);
    float x = b - d;
    float z = a - c;
    float k = lbl_8037CA40[0];
    float r;
    if (z == k) {
        if (x == k) r = k;
        else if (x <= k) r = -lbl_80406F68 * lbl_8037CA44[0];
        else r = lbl_80406F68 * lbl_8037CA44[0];
    } else {
        r = fn_8018C24C(x, z);
    }
    fn_802AB5A4(o, ch, r);
}
