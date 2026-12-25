#include "port/types.h"
extern "C" {
void EngineGlobals__ConstructOrDestroyStatics(int, unsigned int);
}
extern "C" void fn_801D591C(void) { EngineGlobals__ConstructOrDestroyStatics(1, 0xffffu); }
