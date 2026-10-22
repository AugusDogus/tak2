#include "port/types.h"
extern "C" void fn_80294BF0(char*);
extern "C" char* fn_80293088(int, char*, char*, int, int, int, int, int, int);
extern "C" void fn_8009BD6C(char* p, int a) { char* q = PORT_F(GP(char), p, 0x5ec); if (q) { fn_80294BF0(q); PORT_F(S32, p, 0x5ec) = 0; } PORT_F(GP(char), p, 0x5ec) = fn_80293088(a, p + 0x34, p + 0x64, 0, 0, 0, 0, 0, -1); }
