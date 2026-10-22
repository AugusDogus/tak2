#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8020D3A0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" float lbl_8037ED6C[];
extern "C" float lbl_8037ED70[];
extern "C" int fn_8020D3A0(F32*, int, int, int, int);
extern "C" int fn_8020EE2C(F32* o, int pa4, int pa5, int pa6, int pa7) {
    float t[12];
    if (fn_8020D3A0(t, pa4, pa5, pa6, pa7)) {
        o[0] = t[0]; o[1] = t[1]; o[2] = t[2];
        float z = lbl_8037ED70[0];
        o[4] = t[3]; o[5] = t[4]; o[6] = t[5];
        o[8] = t[6]; o[9] = t[7]; o[10] = t[8];
        o[14] = z; o[3] = z; o[7] = z; o[11] = z; o[12] = z; o[13] = z;
        o[15] = lbl_8037ED6C[0];
        return 1;
    } else {
        float one = lbl_8037ED6C[0];
        o[0] = one;
        o[15] = one;
        float z = lbl_8037ED70[0];
        o[14] = z; o[1] = z; o[2] = z; o[3] = z; o[4] = z;
        o[5] = one;
        o[6] = z; o[7] = z; o[8] = z; o[9] = z;
        o[10] = one;
        o[11] = z; o[12] = z; o[13] = z;
        return 0;
    }
}
