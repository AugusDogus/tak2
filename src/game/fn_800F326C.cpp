#include "port/types.h"
extern "C" char lbl_8036A170[];
extern "C" void fn_8029F9D8(char*);
extern "C" void fn_800F326C(char* p, int f) { PORT_F(GP(char), p, 0x14) = lbl_8036A170; fn_8029F9D8(PORT_F(GP(char), p, 0x10)); PORT_F(S32, p, 0x10) = 0; if (f & 1) delete p; }
