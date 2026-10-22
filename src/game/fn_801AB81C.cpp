#include "port/types.h"
extern "C" void fn_801ABE60(void*);
extern "C" int fn_801AB81C(char* p) { fn_801ABE60(p); PORT_F(S32, p, 4) = 0; return 1; }
