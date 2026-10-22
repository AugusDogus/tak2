#include "port/types.h"
extern "C" int fn_80293088(int, char*, int, int, int, int, int, int, int);
extern "C" void fn_800A09C4(char* p, int a) { PORT_F(S32, p, 0x36c) = fn_80293088(a, p + 0x34, 0, 0, 0, 0, 0, 0, -1); }
