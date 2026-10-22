#include "port/types.h"
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_8015AB24(char* p) { if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) fn_801187FC(PORT_F(GP(char), p, 0), 0x6c00, 0, 0, 0, 1); }
