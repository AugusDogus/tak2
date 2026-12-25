// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
extern "C" int fn_801AE368(char* p, int n) { if (!PORT_F(S32, p, 0xe4)) return 0; if (!PORT_F(S32, p, 0x44f4)) return 0; if (PORT_F(S32, p, 0x44f8)) return 0; PORT_F(S32, p, 0x44f8) = 0; PORT_F(S32, p, 0x44fc) = 0; PORT_F(S32, p, 0x4500) = n * n; return 1; }
