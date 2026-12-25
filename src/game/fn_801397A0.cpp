#include "port/types.h"
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void HitTripWire(char* p) { char* q = PORT_F(GP(char), p, 0); U32 v = PORT_F(U32, q, 0x1dc); if (v & 1) { PORT_F(U32, q, 0x1dc) = v & ~1; CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x1500, 0, 0, 0, 1); } }
