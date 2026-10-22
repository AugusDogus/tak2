#include "port/types.h"
extern "C" void fn_80177BD4(char*);
extern "C" void fn_801C0E70(char*);
extern "C" void fn_801768AC(char* p) { fn_80177BD4(p + 0xa5c); if (PORT_F(S32, p, 0x98c)) fn_801C0E70(p + 0x98c); if (PORT_F(S32, p, 0x990)) fn_801C0E70(p + 0x990); if (PORT_F(S32, p, 0x978)) fn_801C0E70(p + 0x978); if (PORT_F(S32, p, 0x97c)) fn_801C0E70(p + 0x97c); if (PORT_F(S32, p, 0x984)) fn_801C0E70(p + 0x984); if (PORT_F(S32, p, 0x988)) fn_801C0E70(p + 0x988); if (PORT_F(S32, p, 0x980)) fn_801C0E70(p + 0x980); if (PORT_F(S32, p, 0x994)) fn_801C0E70(p + 0x994); }
