#include "port/types.h"
extern "C" void fn_8015DD10(char*, int);
extern "C" void fn_8015CD14(char* p) { if (!PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) { PORT_F(U32, p, 0x1c4) |= 0x08000000; fn_8015DD10(p, 1); } }
