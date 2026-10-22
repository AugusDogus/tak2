#include "port/types.h"
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_8017C678(char* p) { if (PORT_F(S32, p, 0x16c)) { fn_801187FC(PORT_F(GP(char), p, 0), 0x6a00, 1, 1, 0, 1); PORT_F(S32, p, 0x190) = 1; } }
