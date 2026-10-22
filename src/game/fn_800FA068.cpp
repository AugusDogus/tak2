#include "port/types.h"
extern "C" void fn_800FA334(char*, char*, int);
extern "C" void fn_800FA068(char* p, char* q, int b) { for (char* n = PORT_F(GP(char), q, 0x1c); n; n = PORT_F(GP(char), n, 0x28)) { char* r = PORT_F(GP(char), n, 0x1c); if (PORT_F(S32, r, 0x14) == 10) fn_800FA334(p, r + 0x30, b); } }
