// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" F32 lbl_80363144[];
extern "C" void fn_8020069C(char*);
extern "C" void fn_80142E74(char* p, float d) { float k = lbl_80363144[0]; float v = PORT_F(F32, p, 0x74); if (v != k) { v -= d; PORT_F(F32, p, 0x74) = v; if (v < k) PORT_F(F32, p, 0x74) = k; } int n = PORT_F(S32, p, 0xb0); if (n > 0) { n--; PORT_F(S32, p, 0xb0) = n; if (!n && PORT_F(GP(char), p, 0xac)) { fn_8020069C(PORT_F(GP(char), p, 0xac)); PORT_F(S32, p, 0xac) = n; } } }
