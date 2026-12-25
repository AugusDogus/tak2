#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8020D3A0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
struct M33 { F32 m[9]; };
struct M44 {
    F32 m[16];
    void Set(const M33& r) {
        m[0] = r.m[0]; m[1] = r.m[1]; m[2] = r.m[2]; m[3] = 0.0f;
        m[4] = r.m[3]; m[5] = r.m[4]; m[6] = r.m[5]; m[7] = 0.0f;
        m[8] = r.m[6]; m[9] = r.m[7]; m[10] = r.m[8]; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
extern "C" int fn_8020D3A0(M33*, int, int, int, int);
extern "C" int fn_8020EE2C(M44* o, int a, int b, int c, int d) {
    M33 t;
if (!fn_8020D3A0(&t, a, b, c, d)) { o->SetIdentity(); return 0; } o->Set(t); return 1;}
