#include "port/types.h"
extern "C" void fn_80093CFC(char* p) { int n = PORT_F(S32, p, 0x7c4); if (n > 0) PORT_F(S32, p, 0x7c4) = n - 1; }
