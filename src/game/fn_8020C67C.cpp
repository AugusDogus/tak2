#include "port/types.h"
extern "C" {
void fn_8020BE48(int, unsigned int);
}
extern "C" void fn_8020C67C(void) { fn_8020BE48(1, 0xffffu); }
