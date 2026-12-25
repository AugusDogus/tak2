#include "port/types.h"
extern "C" void fn_800B6A34(char*, int);
extern "C" void CEnemy_SetState(char*, int);
extern "C" int fn_800B751C(char* p) { switch (PORT_F(S32, p, 0x824)) { case 3: if (PORT_F(S32, p, 0x898) == 4 || PORT_F(S32, p, 0x898) == 2) return 1; fn_800B6A34(p, 0); case 0: case 2: case 5: case 9: CEnemy_SetState(p, 0xd); case 7: case 8: return 1; default: return 0; } }
