#include "port/types.h"
extern "C" void CEnemy_SetState(char*, int);
extern "C" int fn_800B74C4(char* p) { switch (PORT_F(S32, p, 0x824)) { case 0: case 2: case 3: case 5: CEnemy_SetState(p, 0x18); return 1; } return 0; }
