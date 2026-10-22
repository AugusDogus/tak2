#include "port/types.h"
extern "C" {
void fn_802B1210(int, unsigned int);
}
extern "C" void fn_802B18B4(void) { fn_802B1210(0, 0xffffu); }
