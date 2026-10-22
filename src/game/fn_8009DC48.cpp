#include "port/types.h"
extern "C" char* fn_8009FC94(char*, char*, int);
extern "C" void fn_8009D3D8(char*);
extern "C" void fn_8009DC48(char* p) { if (!PORT_F(S32, p, 0x40c)) { char* m = PORT_F(GP(char), p, 0x80); char* s; if (PORT_F(U16, m, 2) & 4) s = PORT_F(GP(char), PORT_F(GP(char), m, 0x78), 0); else s = PORT_F(GP(char), m, 0x78); char* n = s + 0x30; if (n && *(U8*)n) PORT_F(GP(char), p, 0x40c) = fn_8009FC94(p, n, 0); if (!PORT_F(S32, p, 0x40c)) return; } fn_8009D3D8(p); }
