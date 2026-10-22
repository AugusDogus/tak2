#include "port/types.h"
extern "C" void fn_800D7FA4(char* p, int f) { if (PORT_F(GP(char), p, 0x54e8)) delete PORT_F(GP(char), p, 0x54e8); if (PORT_F(GP(char), p, 0x54d0)) delete PORT_F(GP(char), p, 0x54d0); if (PORT_F(GP(char), p, 4)) delete PORT_F(GP(char), p, 4); if (f & 1) delete p; }
