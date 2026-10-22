#include "port/types.h"
extern "C" {
void fn_802B1210(int, unsigned int);
}
extern "C" void fn_802B1888(void) { fn_802B1210(1, 0xffffu); }
