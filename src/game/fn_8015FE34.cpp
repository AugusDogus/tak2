#include "port/types.h"
extern "C" void fn_801554D0(char*);
extern "C" void fn_802A4D94(char*);
extern "C" void fn_8015FE34(char* p) { fn_801554D0(p + 0x110); PORT_F(U8, PORT_F(GP(char), p, 0), 0x6330) = PORT_F(U8, p, 0x169); PORT_F(U8, PORT_F(GP(char), p, 0), 0x632f) = PORT_F(U8, p, 0x168); U8 a = PORT_F(U8, p, 0x16a); U8 b = PORT_F(U8, p, 0x16b); char* q = PORT_F(GP(char), p, 0xf0); PORT_F(U8, q, 0x28e0) = a; PORT_F(U8, q, 0x28e1) = b; if (PORT_F(GP(char), p, 0x18c)) fn_802A4D94(PORT_F(GP(char), p, 0x18c)); }
