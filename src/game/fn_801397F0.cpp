#include "port/types.h"
extern "C" float fn_802AB6B8(char*, int);
extern "C" float fn_8018D25C(float);
extern "C" float fn_8018D424(float);
extern "C" void fn_801397F0(char* p) { float f = fn_802AB6B8(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); PORT_F(F32, PORT_F(GP(char), p, 0), 0x6c) = f * fn_8018D25C(PORT_F(F32, PORT_F(GP(char), p, 0), 0x36c)); PORT_F(F32, PORT_F(GP(char), p, 0), 0x64) = f * fn_8018D424(PORT_F(F32, PORT_F(GP(char), p, 0), 0x36c)); }
