#include "port/types.h"
extern "C" int AnimationTable__GetById(int, int);
extern "C" void fn_8026F8F4(char*);
extern "C" void fn_80117C2C(char* p, int i) { if (i >= 0) { char* q = PORT_F(GP(char), p, 0x80); char* s = q + 0x11c; int r = AnimationTable__GetById(PORT_F(S32, q, 0x168), i); if (PORT_F(S32, s, 0xc) != r) return; } fn_8026F8F4(PORT_F(GP(char), p, 0x80)); }
