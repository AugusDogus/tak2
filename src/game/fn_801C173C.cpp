#include "port/types.h"
extern "C" {
void Sound__ConstructOrDestroyStatics(int, unsigned int);
}
extern "C" void fn_801C173C(void) { Sound__ConstructOrDestroyStatics(1, 0xffffu); }
