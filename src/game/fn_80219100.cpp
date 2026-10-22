#include "port/types.h"
extern "C" {
void fn_80218DBC(int, unsigned int);
}
extern "C" void fn_80219100(void) { fn_80218DBC(1, 0xffffu); }
