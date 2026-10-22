#include "port/types.h"
extern "C" F32 lbl_803658E0[];
extern "C" F32 lbl_803658E4[];
extern "C" void fn_80177E74(char*, int, float);
extern "C" void fn_8016C3B8(char* p) { float k = lbl_803658E0[0]; char* r = p + 0xa5c; F32* v = (F32*)(PORT_F(GP(char), p, 0) + 0x64); v[0] = k; v[2] = k; v[1] = k; F32* w = (F32*)(p + 0xbec); w[0] = k; w[2] = k; w[1] = k; fn_80177E74(r, 0, k); fn_80177E74(r, 1, k); fn_80177E74(r, 2, k); PORT_F(S32, p, 0x944) = 0; PORT_F(F32, p, 0xbec) = lbl_803658E4[0]; }
