#include "port/types.h"
extern "C" F32 lbl_80364BF4[];
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
static inline bool Both(char* q) { bool r = false; if (PORT_F(S32, q, 0x2824) && PORT_F(S32, q, 0x2850)) r = true; return r; }
extern "C" void fn_8015E1B0(char* p) { int b = Both(PORT_F(GP(char), p, 0xf0)); if (b) return; S32 v = PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824); if (v) { CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x300, 0, 0, 0, 1); PORT_F(S32, p, 0x1f8) = 1; PORT_F(S32, p, 0x1fc) = b; PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x280c) = b; return; } if (!PORT_F(S32, p, 0x1f8)) return; if (PORT_F(F32, PORT_F(GP(char), p, 0), 0x68) <= lbl_80364BF4[0]) return; CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x300, 1, 0, 0, 1); PORT_F(S32, p, 0x1fc) = 1; PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x280c) = 1; PORT_F(S32, p, 0x1f8) = v; }
