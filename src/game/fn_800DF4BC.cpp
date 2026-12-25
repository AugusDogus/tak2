#include "port/types.h"
extern "C" void fn_800DB0E0(char*);
extern "C" void CSimple_UpdateCollisionMask(char*);
extern "C" void fn_800DF4BC(char* p) { fn_800DB0E0(p + 0x40c); if (!PORT_F(S32, p, 0x5f0)) { int one = 1; PORT_F(S32, p, 0x250) = one; PORT_F(S32, p, 0x24c) = one; CSimple_UpdateCollisionMask(p); PORT_F(S32, p, 0x5f0) = one; } }
