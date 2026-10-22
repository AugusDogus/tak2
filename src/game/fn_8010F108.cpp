#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_80119B44(char*);
extern "C" void fn_8010F108(char* p, int f) { if (PORT_F(S32, lbl_80404F64, 0x38dc)) return; char* q = PORT_F(GP(char), p, 0x330); if (!q) return; int old = PORT_F(S32, q, 8); int v = 0; if (f && PORT_F(S32, q, 4)) v = 1; PORT_F(S32, q, 8) = v; PORT_F(S32, q, 0xc) = v; if (old && !f) fn_80119B44(PORT_F(GP(char), p, 0x330)); }
