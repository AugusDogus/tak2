#include "port/types.h"
extern "C" F32 lbl_80360A48[];
extern "C" float sinf(float);
extern "C" float cosf(float);
extern "C" void fn_80123C28(char* p) { char* q = PORT_F(GP(char), p, 0xf0); PORT_F(F32, p, 0x1c8) = PORT_F(F32, q, 0xac) * PORT_F(F32, p, 0x1b4); PORT_F(F32, p, 0x1cc) = PORT_F(F32, q, 0xac) * PORT_F(F32, p, 0x1b8); PORT_F(F32, p, 0x1dc) = PORT_F(F32, q, 0xac) * PORT_F(F32, p, 0x1c0); float c = -sinf(PORT_F(F32, p, 0x1c4)); float s = cosf(PORT_F(F32, p, 0x1c4)); F32* v = (F32*)(p + 0x1d0); v[0] = lbl_80360A48[0]; v[1] = c; v[2] = s; }
