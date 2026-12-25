#include "port/types.h"
extern "C" {
extern S32 lbl_80405F90;
extern F32 lbl_803D555C[3];
extern const F32 lbl_8037CAB0[];
}
// Returns the next 3-float record at the cursor, or a static default record (filled with FLT_MAX on first use).
extern "C" F32* PropertyStream__ReadVector(char* o)
{
    if (!lbl_80405F90) {
        float v = lbl_8037CAB0[0];
        lbl_803D555C[1] = v;
        lbl_803D555C[0] = v;
        lbl_80405F90 = 1;
        lbl_803D555C[2] = v;
    }
    F32* p = PORT_F(F32*, o, 0);
    if (p) {
        PORT_F(F32*, o, 0) = p + 3;
        return p;
    }
    return lbl_803D555C;
}
