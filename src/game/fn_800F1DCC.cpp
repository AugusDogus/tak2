#include "port/types.h"
extern "C" const F32 lbl_8035E3B8[]; extern "C" S32 lbl_804050E8;
extern "C" int EffectHandle__GetInfo(char*, int, GP(F32)*, int, int); extern "C" int fn_8029F8BC(char*, int);
static inline void SetA(char* p, int a) { fn_8029F8BC(PORT_F(GP(char), p, 0x10), a); fn_8029F8BC(PORT_F(GP(char), p, 0x24), a); fn_8029F8BC(PORT_F(GP(char), p, 0x38), a); fn_8029F8BC(PORT_F(GP(char), p, 0x4c), a); fn_8029F8BC(PORT_F(GP(char), p, 0x60), a); }
extern "C" void fn_800F1DCC(char* p) { GP(F32) q; GP(F32)* qq = &q; float k = lbl_8035E3B8[0]; char* e = p + 8; F32* s = (F32*)(p + 0x64); for (int i = 2; i; i--) { EffectHandle__GetInfo(PORT_F(GP(char), e, 8), 0, qq, 0, 0); float v = *s++ * k; q[0] = v; q[3] = v + PORT_F(F32, e, 0); q[6] = v + PORT_F(F32, e, 0); q[9] = v; e += 0x14; } if (lbl_804050E8) SetA(p, 0); else SetA(p, 0xff); }
