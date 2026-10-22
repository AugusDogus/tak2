#include "port/types.h"
extern "C" F32 lbl_80360BFC[];
extern "C" void fn_80131DD0(char*);
extern "C" void fn_8012959C(char* p) { float k = lbl_80360BFC[0]; char* q = PORT_F(GP(char), p, 0xf0); PORT_F(S32, q, 0x27e4) = 3; PORT_F(F32, q, 0x27f0) = k; int s = PORT_F(S32, p, 0x150); if (s) { q = PORT_F(GP(char), p, 0xf0); s = 6; } else { q = PORT_F(GP(char), p, 0xf0); PORT_F(F32, q, 0x27f8) = k; } PORT_F(S32, q, 0x27f4) = s; fn_80131DD0(PORT_F(GP(char), p, 0xf0)); }
