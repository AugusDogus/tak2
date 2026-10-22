#include "port/types.h"
extern "C" void fn_800DA480(char*, char*);
extern "C" void fn_800B627C(char*, int);
extern "C" void fn_800D7FA4(char*, int);
extern "C" void fn_800B64D0(char* p) { fn_800DA480(PORT_F(GP(char), p, 0xa7c), p); if (!PORT_F(S32, PORT_F(GP(char), p, 0xa7c), 8)) { fn_800B627C(p, PORT_F(S32, p, 0x858)); char* q = PORT_F(GP(char), p, 0xa7c); if (q) fn_800D7FA4(q, 3); } PORT_F(S32, p, 0xa7c) = 0; }
