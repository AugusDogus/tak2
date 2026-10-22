#include "port/types.h"
extern "C" F32 lbl_80360030[];
extern "C" F32 lbl_80360034[];
extern "C" const F32 lbl_80406F68;
extern "C" float fn_8018C24C(float, float);
extern "C" float fn_80119DF0(char* p, float a, float b) { a = -a; float z = lbl_80360030[0]; if (b == z) { if (a == z) return z; if (a > z) return lbl_80406F68 * lbl_80360034[0]; return -lbl_80406F68 * lbl_80360034[0]; } return fn_8018C24C(a, b); }
// ppcdiff-run: PPC_ARGS=f2=0.0
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=0.0
// ppcdiff-run: PPC_ARGS=f1=-1.0,f2=0.0
