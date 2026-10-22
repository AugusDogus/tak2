#include "port/types.h"
extern "C" void fn_800BF974(char*);
extern "C" void fn_800BFC74(char*);
extern "C" void fn_800BF934(char* p) { switch (PORT_F(S32, p, 0x824)) { case 2: fn_800BF974(p); break; case 7: fn_800BFC74(p); break; } }
