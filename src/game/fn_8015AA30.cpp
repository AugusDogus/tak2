#include "port/types.h"
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
static inline bool Both(char* q) { bool r = false; if (PORT_F(S32, q, 0x2824) && PORT_F(S32, q, 0x2850)) r = true; return r; }
extern "C" void fn_8015AA30(char* p) { if (!Both(PORT_F(GP(char), p, 0xf0)) && PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x300, 0, 0, 0, 1); }
