#include "port/types.h"
extern "C" void fn_802D3DB4(char*);
extern "C" void fn_802D3E30(char*);
extern "C" void fn_801821C8(char* p, int f) { if (f && PORT_F(S32, p, 0x810c)) fn_802D3DB4(p + 0x4e2c); else fn_802D3E30(p + 0x4e2c); int v = 0; if (f && PORT_F(S32, p, 0x810c)) v = 1; PORT_F(S32, p, 0x6b10) = v; }
