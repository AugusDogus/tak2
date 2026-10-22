#include "port/types.h"
extern "C" {
void fn_8000FB9C(int, unsigned int);
}
extern "C" void fn_8000FDE0(void) { fn_8000FB9C(1, 0xffffu); }
