#include "port/types.h"
extern "C" void fn_80177BD4(char*);
extern "C" void SfxLoop_Stop(char*);
extern "C" void fn_801768AC(char* p) { fn_80177BD4(p + 0xa5c); if (PORT_F(S32, p, 0x98c)) SfxLoop_Stop(p + 0x98c); if (PORT_F(S32, p, 0x990)) SfxLoop_Stop(p + 0x990); if (PORT_F(S32, p, 0x978)) SfxLoop_Stop(p + 0x978); if (PORT_F(S32, p, 0x97c)) SfxLoop_Stop(p + 0x97c); if (PORT_F(S32, p, 0x984)) SfxLoop_Stop(p + 0x984); if (PORT_F(S32, p, 0x988)) SfxLoop_Stop(p + 0x988); if (PORT_F(S32, p, 0x980)) SfxLoop_Stop(p + 0x980); if (PORT_F(S32, p, 0x994)) SfxLoop_Stop(p + 0x994); }
