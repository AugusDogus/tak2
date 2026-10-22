#include "port/types.h"
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" char* fn_801785D4(char*);
static inline void Set6(char* n, char* p) { PORT_F(F32, n, 8) = PORT_F(F32, p, 0x14); PORT_F(F32, n, 0xc) = PORT_F(F32, p, 0x18); PORT_F(F32, n, 0x10) = PORT_F(F32, p, 0x1c); PORT_F(F32, n, 0x14) = PORT_F(F32, p, 0x14); PORT_F(F32, n, 0x18) = PORT_F(F32, p, 0x18); PORT_F(F32, n, 0x1c) = PORT_F(F32, p, 0x1c); }
extern "C" void fn_80177D30(char* p) { char* n = fn_801785D4(p); if (!n) { n = (char*)operator new(0x28); Memset(n, 0, 0x28); PORT_F(GP(char), p, 0x164) = n; PORT_F(S32, n, 0x20) = PORT_F(S32, p, 0x4c); Set6(n, p); } if (PORT_F(S32, n, 0)) { PORT_F(F32, n, 0x14) = PORT_F(F32, p, 0x14); PORT_F(F32, n, 0x18) = PORT_F(F32, p, 0x18); PORT_F(F32, n, 0x1c) = PORT_F(F32, p, 0x1c); } else Set6(n, p); }
