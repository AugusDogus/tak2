#include "port/types.h"
extern "C" void fn_800E9E74(char* p, int n) { if (PORT_F(GP(U16), p, 0x2c)) delete[] PORT_F(GP(U16), p, 0x2c); PORT_F(GP(U16), p, 0x2c) = (U16*)operator new[](n * 2); for (int i = 0; i < n; i++) PORT_F(GP(U16), p, 0x2c)[i] = 0xffff; }
