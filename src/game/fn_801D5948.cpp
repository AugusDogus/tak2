#include "port/types.h"
extern "C" {
void EngineGlobals__ConstructOrDestroyStatics(int, unsigned int);
}
extern "C" void fn_801D5948(void) { EngineGlobals__ConstructOrDestroyStatics(0, 0xffffu); }
