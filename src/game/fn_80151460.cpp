#include "port/types.h"
extern "C" void fn_80130734(char*);
extern "C" void fn_80131CCC(char*);
extern "C" void fn_80151604(char*);
extern "C" void fn_80151460(char* p) { fn_80130734(PORT_F(GP(char), p, 0xf0)); fn_80131CCC(PORT_F(GP(char), p, 0xf0)); fn_80151604(p); }
