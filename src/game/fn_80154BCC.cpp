#include "port/types.h"
extern "C" void fn_800B01E0(char*, float);
extern "C" void fn_80154BCC(char* p, float a, float b) { char* q = PORT_F(GP(char), p, 8); if (PORT_F(U32, q, 8) & 0x40000000) a = -a; char* o = PORT_F(GP(char), q, 0xc); if (o) fn_800B01E0(o + 0x410, a); PORT_F(F32, PORT_F(GP(char), p, 8), 0x2c) = b; }
