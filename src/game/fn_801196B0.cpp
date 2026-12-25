#include "port/types.h"
extern "C" void SfxLoop_Stop(char*);
extern "C" void fn_801196B0(char* p) { if (PORT_F(S32, p, 0x652c)) SfxLoop_Stop(p + 0x652c); if (PORT_F(S32, p, 0x6530)) SfxLoop_Stop(p + 0x6530); }
