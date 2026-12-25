#include "port/types.h"
extern "C" void CSimple_UpdateCollisionMask(char*);
extern "C" void fn_80207B68(char*);
extern "C" void fn_800B3124(char* p) { int t1 = 1; if (PORT_F(S32, p, 0x928) == 5 && PORT_F(S32, p, 0x934) != 1) { if (!PORT_F(S32, p, 0x24c)) { PORT_F(S32, p, 0x250) = t1; CSimple_UpdateCollisionMask(p); } } else fn_80207B68(p); }
