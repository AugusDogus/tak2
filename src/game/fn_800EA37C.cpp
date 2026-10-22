#include "port/types.h"
extern "C" void fn_80294BF0(char*);
extern "C" void fn_800EA37C(char* p, int f) { if (PORT_F(GP(char), p, 0x22c)) delete PORT_F(GP(char), p, 0x22c); if (PORT_F(GP(char), p, 0x230)) fn_80294BF0(PORT_F(GP(char), p, 0x230)); if (PORT_F(GP(char), p, 0x234)) fn_80294BF0(PORT_F(GP(char), p, 0x234)); if (PORT_F(GP(char), p, 0x238)) fn_80294BF0(PORT_F(GP(char), p, 0x238)); if (f & 1) delete p; }
