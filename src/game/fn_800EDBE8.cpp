#include "port/types.h"
extern "C" int fn_800EDBE8(char* p, S32* a, S32* b) { if (PORT_F(S32, p, 0x14) || !a || PORT_F(S32, p, 0x18) || !b) return 0; PORT_F(GP(S32), p, 0x14) = a; PORT_F(GP(S32), p, 0x18) = b; int x = *a; PORT_F(S32, p, 0x1c) = x; int y = *b; PORT_F(S32, p, 0x20) = y; PORT_F(S32, p, 0) = x * y; return 1; }
