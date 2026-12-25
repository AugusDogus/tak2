#include "port/types.h"
extern "C" { extern S32 gMainPool[]; void fn_801BAD74(int x); }
extern "C" void fn_801B8A0C(void) { fn_801BAD74(gMainPool[0]); }
