#include "port/types.h"
extern "C" void fn_801554D0(char*);
extern "C" void fn_801598F8(char* p) { fn_801554D0(p + 0x110); PORT_F(U8, PORT_F(GP(char), p, 0), 0x6330) = PORT_F(U8, p, 0x199); PORT_F(U8, PORT_F(GP(char), p, 0), 0x632f) = PORT_F(U8, p, 0x198); unsigned char x = PORT_F(U8, p, 0x19a); unsigned char y = PORT_F(U8, p, 0x19b); char* q = PORT_F(GP(char), p, 0xf0); PORT_F(U8, q, 0x28e0) = x; PORT_F(U8, q, 0x28e1) = y; }
