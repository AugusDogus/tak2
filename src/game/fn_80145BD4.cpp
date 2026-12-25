#include "port/types.h"
extern "C" void fn_80142EF8(char*);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
static inline int Kind(char* g) { return PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), g, 0x80), 0xf0), 0xa); }
extern "C" void fn_80145BD4(char* p) { fn_80142EF8(PORT_F(GP(char), p, 0xc)); char* g = PORT_F(GP(char), p, 0); int s = Kind(g); if (PORT_F(S32, p, 0x168)) { PORT_F(U32, g, 0x1dc) |= 4; s = 0xc06; } else if (PORT_F(S32, p, 8)) s = 0xc05; switch (s) { case 0xc01: case 0xc02: case 0xc03: case 0xc04: case 0xc07: { int m = PORT_F(S32, p, 0x16c); if (!m) s = 0xc02; else if (m == 2) s = 0xc03; else if ((U32)(s - 0xc03) <= 1) s = 0xc04; else s = 0xc01; break; } case 0xc05: if (!PORT_F(S32, p, 8)) s = 0xc07; break; } if (s != Kind(PORT_F(GP(char), p, 0))) CAvatar_StartAnimation(PORT_F(GP(char), p, 0), (U16)s, 1, 0, 0, 1); }
