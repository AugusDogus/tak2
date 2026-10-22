#include "port/types.h"
extern "C" void fn_8013C2A4(char*, int);
extern "C" void fn_801380B4(char* p) { fn_8013C2A4(p, 0); PORT_F(S32, p, 0x2824) = 1; }
