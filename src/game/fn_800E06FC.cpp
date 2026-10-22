#include "port/types.h"
extern "C" void fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_800E06FC(char* p) { if (!PORT_F(S32, p, 0x9cc)) fn_8023B8C8(p, 0x100, 1, 0, 0); }
