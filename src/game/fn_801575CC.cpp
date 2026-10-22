#include "port/types.h"
extern "C" void fn_80151F18(char*);
extern "C" void fn_801550A0(char*);
extern "C" void fn_801575CC(char* p) { fn_80151F18(PORT_F(GP(char), p, 0xf0)); fn_801550A0(p + 0xf4); }
