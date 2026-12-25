#include "port/types.h"
extern "C" {
void Collide__ConstructOrDestroyStatics(int, unsigned int);
}
extern "C" void fn_802383D0(void) { Collide__ConstructOrDestroyStatics(1, 0xffffu); }
