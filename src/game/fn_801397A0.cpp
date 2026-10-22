#include "port/types.h"
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_801397A0(char* p) { char* q = PORT_F(GP(char), p, 0); U32 v = PORT_F(U32, q, 0x1dc); if (v & 1) { PORT_F(U32, q, 0x1dc) = v & ~1; fn_801187FC(PORT_F(GP(char), p, 0), 0x1500, 0, 0, 0, 1); } }
