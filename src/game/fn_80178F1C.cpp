#include "port/types.h"
extern "C" F32 lbl_80365DEC[];
extern "C" U32 lbl_8040518C;
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" void fn_801797C4(char*, int, int, U32*);
extern "C" void fn_80178BB0(char*, U32*, char*, int, int, float);
extern "C" void fn_80178F1C(char* p, U32* fl, char* b, float t) { Memset(fl, 0, 0x14); if (PORT_F(S32, p, 0x48)) { char* c = PORT_F(GP(char), p, 0x5c); if (PORT_F(S32, p, 0) == 2 || (c && PORT_F(S32, c, 0x14) != 5) || PORT_F(S32, p, 0x164)) fn_801797C4(p, 1, 0, fl); fn_80178BB0(p, fl, b, PORT_F(S32, p, 0x24), 6, t); } float k = lbl_80365DEC[0]; U32 m = lbl_8040518C; F32* s = (F32*)(p + 8); F32* d = (F32*)(p + 0x168); for (int i = 0; i < 3; i++) { float v = s[i]; if (!(__builtin_fabsf(v - d[i]) < k)) { d[i] = v; *fl |= m; } } }
