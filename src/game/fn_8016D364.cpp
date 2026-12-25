#include "port/types.h"
extern "C" void fn_800512BC(char*);
extern "C" int fn_801C0D58(char*, float);
extern "C" void SfxLoop_Stop(char*);
extern "C" void fn_8016D364(char* p) { PORT_F(S32, p, 0xcfc) = 1; fn_800512BC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x60fc)); fn_801C0D58(PORT_F(GP(char), p, 0x978), 0.0f); fn_801C0D58(PORT_F(GP(char), p, 0x97c), 0.0f); SfxLoop_Stop(p + 0x994); }
