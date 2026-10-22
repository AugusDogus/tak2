#include "port/types.h"
extern "C" const F32 lbl_80365DDC[];
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" char* fn_801785D4(char*);
extern "C" void fn_80178328(char* p, int a) { PORT_F(S32, p, 0x5c) = a; char* n = fn_801785D4(p); if (!n || PORT_F(S32, n, 0)) { n = (char*)operator new(0x28); Memset(n, 0, 0x28); if (!PORT_F(GP(char), p, 0x164)) PORT_F(GP(char), p, 0x164) = n; PORT_F(GP(char), fn_801785D4(p), 0x24) = n; PORT_F(S32, n, 0x20) = PORT_F(S32, p, 0x4c); PORT_F(F32, n, 8) = PORT_F(F32, p, 0x14); PORT_F(F32, n, 0xc) = PORT_F(F32, p, 0x18); PORT_F(F32, n, 0x10) = PORT_F(F32, p, 0x1c); PORT_F(F32, n, 0x14) = PORT_F(F32, p, 0x14); PORT_F(F32, n, 0x18) = PORT_F(F32, p, 0x18); PORT_F(F32, n, 0x1c) = PORT_F(F32, p, 0x1c); } PORT_F(S32, n, 0x24) = 0; PORT_F(S32, n, 0) = a; PORT_F(F32, n, 4) = lbl_80365DDC[0]; }
