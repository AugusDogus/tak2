// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETFSEQ=fn_802AB6B8=2.0/1.0/2.0/1.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETFSEQ=fn_802AB6B8=2.0/1.0/2.0/3.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETFSEQ=fn_802AB6B8=2.0/3.0/2.0/1.0
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float fn_802AB6B8(void *, int);
float fn_8018C24C(float, float);
void fn_802AB5A4(void *, int, float);
extern F32 lbl_80406F68;
void fn_801E023C(void *arg0, int arg1) {
    float a;
    float b;
    float c;
    float d;
    float dx;
    float dz;
    float angle;
    float zero;
    a = fn_802AB6B8(arg0, arg1);
    b = fn_802AB6B8(arg0, arg1);
    c = fn_802AB6B8(arg0, arg1);
    d = fn_802AB6B8(arg0, arg1);
    zero = 0.0f;
    dx = b - d;
    dz = a - c;
    if (dz == zero) {
        if (dx == zero) {
            angle = zero;
        } else if (!(dx <= zero)) {
            angle = lbl_80406F68 * 0.5f;
        } else {
            angle = -lbl_80406F68 * 0.5f;
        }
    } else {
        angle = fn_8018C24C(dx, dz);
    }
    fn_802AB5A4(arg0, arg1, angle);
}
}
