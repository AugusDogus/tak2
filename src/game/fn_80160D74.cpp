#include "port/types.h"
extern "C" void fn_8010F108(char*, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int fn_80160D74(char* p) { PORT_F(S32, p, 0x214) = 1; fn_8010F108(PORT_F(GP(char), p, 0), 0); return CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x5800, 0, 0, 0, 1); }
