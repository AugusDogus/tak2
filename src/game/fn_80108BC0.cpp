#include "port/types.h"
extern "C" void fn_80108EA0(char*, char*, int);
extern "C" void fn_80108BC0(char* p, char* q, int b) { for (char* n = PORT_F(GP(char), q, 0x1c); n; n = PORT_F(GP(char), n, 0x28)) { char* r = PORT_F(GP(char), n, 0x1c); if (PORT_F(S32, r, 0x14) == 10 && PORT_F(U8, PORT_F(GP(char), r, 0x1c), 0x5a) != PORT_F(S32, p, 0x48)) fn_80108EA0(p, r + 0x30, b); } }
