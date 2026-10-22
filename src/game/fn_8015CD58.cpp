#include "port/types.h"
extern "C" void fn_8015DD10(char*, int);
extern "C" void fn_8015CD58(char* p) { PORT_F(U32, p, 0x1c4) &= ~0x08000000; fn_8015DD10(p, 0); }
