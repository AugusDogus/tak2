#include "port/types.h"
extern "C" void fn_80136478(char*);
extern "C" void fn_8017D44C(char*);
extern "C" void fn_8017CA84(char* p) { fn_80136478(PORT_F(GP(char), p, 0xf0)); if (PORT_F(S32, p, 0x174)) fn_8017D44C(p); }
