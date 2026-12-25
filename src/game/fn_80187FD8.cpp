#include "port/types.h"
extern "C" {
void StaticInit_GameMgrAndLayers(int, unsigned int);
}
extern "C" void fn_80187FD8(void) { StaticInit_GameMgrAndLayers(1, 0xffffu); }
