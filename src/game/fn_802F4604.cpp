#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
extern "C" { extern const F32 lbl_8038A498[]; extern const F32 lbl_8038A49C[]; void fn_802F46E0(void* o); void fn_802F4898(void* o, float f); }
extern "C" void fn_802F4604(char* o, float f) {
    if (*(S32*)(o + 0xb0) == 0) {
        fn_802F46E0(o);
        fn_802F4898(o, f);
        F32* d = *(GP(F32)*)o;
        F32* s = (F32*)(o + 0x2c);
        float z = lbl_8038A498[0];
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = z;
        d[4] = s[3]; d[5] = s[4]; d[7] = z; d[6] = s[5];
        d[8] = s[6]; d[9] = s[7]; d[11] = z; d[10] = s[8];
        F32* q = (F32*)(o + 0x20);
        d[12] = q[0]; d[13] = q[1]; d[14] = q[2];
        d[15] = lbl_8038A49C[0];
    }
}
