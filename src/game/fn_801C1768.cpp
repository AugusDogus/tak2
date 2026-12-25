#include "port/types.h"
extern "C" {
void Sound__ConstructOrDestroyStatics(int, unsigned int);
}
extern "C" void fn_801C1768(void) { Sound__ConstructOrDestroyStatics(0, 0xffffu); }
