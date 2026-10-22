#include "port/types.h"
extern "C" bool fn_801AE330(char* p) { S8 c = PORT_F(S8, PORT_F(GP(char), p, 0x44f0) + PORT_F(S32, p, 0x44ec) * 0xc, 0x22); return c == 0 || c == -3; }
