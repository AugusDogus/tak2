#include "port/types.h"
extern "C" void fn_80131DD0(char*);
extern "C" void fn_801595B8(char* p) { fn_80131DD0(PORT_F(GP(char), p, 0xf0)); char* q = PORT_F(GP(char), p, 0xf0); PORT_F(S32, p, 0x1b4) = PORT_F(S32, q, 0x2824); PORT_F(S32, p, 0x1b8) = PORT_F(S32, q, 0x282c); }
