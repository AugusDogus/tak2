#include "port/types.h"
extern "C" F32 lbl_80363B94[];
extern "C" float fn_8018D424(float);
extern "C" float fn_8018D25C(float);
extern "C" float fn_8018C46C(float);
extern "C" void fn_8014B248(char* p) { char* r = PORT_F(GP(char), p, 0x18c); PORT_F(F32, p, 0x22c) = PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0xac) * PORT_F(F32, r, 4); float c = PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0xc) * fn_8018D424(PORT_F(F32, r, 0x10)); float s = fn_8018D25C(PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0x10)); F32* v = (F32*)(p + 0x230); v[0] = lbl_80363B94[0]; v[1] = c; v[2] = PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0xc) * s; PORT_F(F32, p, 0x258) = fn_8018C46C(-PORT_F(F32, p, 0x254) * PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0xac)); }
