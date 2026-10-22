#include "port/types.h"
extern "C" {
void fn_8020BE48(int, unsigned int);
}
extern "C" void fn_8020C6A8(void) { fn_8020BE48(0, 0xffffu); }
