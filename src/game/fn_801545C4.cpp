#include "port/types.h"
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int fn_800AFD0C(char*);
extern "C" void fn_80153B50(char*);
static inline S16 Cur(char* p) { return PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0xf0), 0xa); }
extern "C" void fn_801545C4(char* p) { char* c = PORT_F(GP(char), PORT_F(GP(char), p, 8), 0xc); int a = Cur(p); if (c && fn_800AFD0C(c + 0x410)) PORT_F(S32, p, 0x114) = 1; if (PORT_F(S32, p, 0x114)) { a = 0x2502; fn_80153B50(PORT_F(GP(char), p, 8)); PORT_F(S32, p, 0x114) = 0; } if (a != Cur(p)) CAvatar_StartAnimation(PORT_F(GP(char), p, 0), (U16)a, 0, 0, 0, 1); }
