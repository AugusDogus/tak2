#include "port/types.h"
extern "C" void fn_800DB0E0(char*);
extern "C" void CSimple_UpdateCollisionMask(char*);
extern "C" void fn_800DFA4C(char* p) { if (PORT_F(S32, p, 0x9a4)) { fn_800DB0E0(p + 0x7c8); PORT_F(S32, p, 0x1f8) = 7; CSimple_UpdateCollisionMask(p); PORT_F(U32, p, 0x37c) = 0x80000000; CSimple_UpdateCollisionMask(p); } }
