#include "port/types.h"
extern "C" int fn_80119790(char*, int);
extern "C" void fn_80119780(char*, int);
extern "C" void fn_8012C2CC(char*, int);
extern "C" void fn_8012C274(char* p) { if (fn_80119790(PORT_F(GP(char), p, 0), 1)) fn_80119780(PORT_F(GP(char), p, 0), 1); else fn_8012C2CC(p, 1); }
