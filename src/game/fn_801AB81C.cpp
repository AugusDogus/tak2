#include "port/types.h"
extern "C" void GameApp__EndCurrentLoop(void*);
extern "C" int fn_801AB81C(char* p) { GameApp__EndCurrentLoop(p); PORT_F(S32, p, 4) = 0; return 1; }
