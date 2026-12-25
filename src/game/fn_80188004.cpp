#include "port/types.h"
extern "C" {
void StaticInit_GameMgrAndLayers(int, unsigned int);
}
extern "C" void fn_80188004(void) { StaticInit_GameMgrAndLayers(0, 0xffffu); }
