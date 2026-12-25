#include "port/types.h"
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_80160F88(char* p) { if (PORT_F(S32, p, 0x21c)) { PORT_F(S32, p, 0x21c) = 0; CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x100, 1, 1, 0, 1); PORT_F(S32, PORT_F(GP(char), p, 0), 0x6374) = PORT_F(S32, p, 0x224); } }
