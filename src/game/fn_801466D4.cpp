#include "port/types.h"
extern "C" void fn_80146CD8(char*);
extern "C" void fn_801466D4(char* p) { fn_80146CD8(p + 8); PORT_F(S32, p, 0x27c) = 0; PORT_F(S32, p, 0x280) = -1; }
