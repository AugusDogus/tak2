#include "port/types.h"
extern "C" void fn_801CE640(char*);
extern "C" void fn_800EDC44(char* p) { fn_801CE640(p); PORT_F(S32, p, 0x14) = 0; PORT_F(S32, p, 0x18) = 0; PORT_F(S32, p, 0x1c) = 0; PORT_F(S32, p, 0x20) = 0; }
