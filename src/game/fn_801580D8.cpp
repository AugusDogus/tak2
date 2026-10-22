#include "port/types.h"
extern "C" void fn_8029D624(char*, int);
extern "C" void fn_801580D8(char* p) { PORT_F(S32, p, 0x114) = 0; fn_8029D624(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 1); }
