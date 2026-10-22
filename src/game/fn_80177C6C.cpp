#include "port/types.h"
extern "C" F32 lbl_80365DB8[];
extern "C" const F32 lbl_80365DB4[];
extern "C" void fn_801788B0(char*, int);
extern "C" void fn_8017854C(char*, int, float);
extern "C" void fn_8020F138(char*);
extern "C" void fn_80177C6C(char* p, int a) { if (PORT_F(GP(char), p, 0x164)) { char* n = PORT_F(GP(char), p, 0x164); do { char* x = n; n = PORT_F(GP(char), x, 0x24); delete x; } while (n); PORT_F(GP(char), p, 0x164) = n; } fn_801788B0(p, a); float k = lbl_80365DB4[0]; PORT_F(F32, p, 0x28) = lbl_80365DB8[0]; PORT_F(S32, p, 4) = 0; PORT_F(F32, p, 0x14) = k; PORT_F(F32, p, 0x18) = k; PORT_F(F32, p, 0x1c) = k; PORT_F(S32, p, 0) = 0; if (PORT_F(S32, p, 0x5c)) fn_8017854C(p, a, k); fn_8020F138(p + 0x38); PORT_F(F32, p, 0x170) = k; PORT_F(F32, p, 0x168) = k; PORT_F(F32, p, 0x16c) = k; }
