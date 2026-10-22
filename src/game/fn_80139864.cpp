#include "port/types.h"
extern "C" float fn_802AB6B8(char*, int);
extern "C" void fn_80139864(char* p) { float f = fn_802AB6B8(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); PORT_F(F32, PORT_F(GP(char), p, 0), 0x68) = f; }
