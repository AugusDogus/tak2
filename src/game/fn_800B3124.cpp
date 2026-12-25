#include "port/types.h"
extern "C" void fn_8020B34C(char*);
extern "C" void fn_80207B68(char*);
extern "C" void fn_800B3124(char* p) { int t1 = 1; if (PORT_F(S32, p, 0x928) == 5 && PORT_F(S32, p, 0x934) != 1) { if (!PORT_F(S32, p, 0x24c)) { PORT_F(S32, p, 0x250) = t1; fn_8020B34C(p); } } else fn_80207B68(p); }
// ppcdiff-run: PPC_POKE=a1+0x928=5
// ppcdiff-run: PPC_POKE=a1+0x928=5,a1+0x934=1
// ppcdiff-run: PPC_POKE=a1+0x928=5,a1+0x934=0,a1+0x24c=0
