#include "port/types.h"
extern "C" F32 lbl_80377ED0[];
extern "C" U8 lbl_80406467;
struct E { S32 v; char pad[0xc]; };
extern "C" void fn_80187E24(char* p) { float k = lbl_80377ED0[0]; PORT_F(U8, p, 0x44) = lbl_80406467; PORT_F(F32, p, 0x98) = k; PORT_F(S32, p, 0x23c) = 0; PORT_F(F32, p, 0x94) = k; PORT_F(S32, p, 0x15c) = 0; PORT_F(S32, p, 0xbc) = 0; PORT_F(S32, p, 0xc0) = 0; PORT_F(S32, p, 0xc4) = 0; PORT_F(S32, p, 0xc8) = 0; E* e = (E*)(p + 0x23c); for (int i = 100; i > 0; i--) e[i].v = 0; PORT_F(S32, p, 0x880) = -1; }
