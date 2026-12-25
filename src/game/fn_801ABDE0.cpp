#include "port/types.h"
extern "C" void GameApp__EndCurrentLoop(void*);
extern "C" int fn_801ABDE0(void* p) { GameApp__EndCurrentLoop(p); return 1; }
