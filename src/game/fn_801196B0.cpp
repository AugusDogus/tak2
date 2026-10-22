#include "port/types.h"
extern "C" void fn_801C0E70(char*);
extern "C" void fn_801196B0(char* p) { if (PORT_F(S32, p, 0x652c)) fn_801C0E70(p + 0x652c); if (PORT_F(S32, p, 0x6530)) fn_801C0E70(p + 0x6530); }
