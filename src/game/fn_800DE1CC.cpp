#include "port/types.h"
extern "C" void SfxLoop_Stop(char*);
extern "C" void fn_800DE1CC(char* p) { if (PORT_F(S32, p, 0x8ac)) { SfxLoop_Stop(p + 0x8ac); PORT_F(S32, p, 0x8ac) = 0; }
PORT_F(S32, p, 0x82c) = 0; PORT_F(S32, p, 0x890) = 0; PORT_F(S32, p, 0x868) = 1; PORT_F(S32, p, 0x894) = 1;
}
