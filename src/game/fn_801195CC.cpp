#include "port/types.h"
extern "C" void fn_80294BF0(char*);
extern "C" void fn_801C0E70(char*);
extern "C" void fn_801195CC(char* p) { char* q = PORT_F(GP(char), p, 0x6528); if (q) { fn_80294BF0(q); PORT_F(S32, p, 0x6528) = 0; } if (PORT_F(S32, p, 0x652c)) fn_801C0E70(p + 0x652c); if (PORT_F(S32, p, 0x6530)) fn_801C0E70(p + 0x6530); }
