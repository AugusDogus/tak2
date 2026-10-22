#include "port/types.h"
extern "C" char* fn_8009FBA4(char*);
extern "C" void fn_800A07A8(char* p, int v) { char* n = fn_8009FBA4((char*)operator new(0xc)); PORT_F(S32, n, 4) = 0; PORT_F(GP(char), n, 8) = PORT_F(GP(char), p, 8); PORT_F(GP(char), p, 8) = n; PORT_F(S32, n, 0) = v; PORT_F(S32, p, 0x18) = PORT_F(S32, p, 0x18) + 1; }
