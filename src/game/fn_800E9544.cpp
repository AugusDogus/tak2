#include "port/types.h"
extern "C" F32 lbl_8035DF84[];
extern "C" F32 lbl_8035DF88[];
extern "C" void fn_800E9544(char* p, int n) { if (PORT_F(GP(char), p, 0x2c)) delete[] PORT_F(GP(char), p, 0x2c); PORT_F(GP(char), p, 0x2c) = (char*)operator new[](n * 0x14); if (n > 0) { float a = lbl_8035DF84[0], b = lbl_8035DF88[0]; for (int i = 0, o = 0; i < n; i++, o += 0x14) { PORT_F(F32, PORT_F(GP(char), p, 0x2c), o) = a; PORT_F(F32, PORT_F(GP(char), p, 0x2c) + o, 4) = a; PORT_F(F32, PORT_F(GP(char), p, 0x2c) + o, 8) = a; PORT_F(F32, PORT_F(GP(char), p, 0x2c) + o, 0xc) = a; PORT_F(F32, PORT_F(GP(char), p, 0x2c) + o, 0x10) = b; } } }
