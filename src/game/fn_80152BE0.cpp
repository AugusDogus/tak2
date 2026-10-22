#include "port/types.h"
extern "C" void fn_80152BE0(char* p, int k) { switch (k) { case 1: PORT_F(GP(char), p, 0xc) = p + 0x354; break; case 2: PORT_F(GP(char), p, 0xc) = p + 0x1bc; break; case 0: PORT_F(GP(char), p, 0xc) = p + 0x10; break; case 3: PORT_F(GP(char), p, 0xc) = p + 0x4c4; break; } PORT_F(S32, p, 8) = PORT_F(S32, p, 0xc); }
