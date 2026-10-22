#include "port/types.h"
extern "C" void fn_800B86F8(char*);
extern "C" void fn_800B87F8(char*);
extern "C" void fn_800B86BC(char* p) { switch (PORT_F(S32, p, 0x824)) { case 11: fn_800B87F8(p); break; case 1: fn_800B86F8(p); break; } }
