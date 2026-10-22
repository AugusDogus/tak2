#include "port/types.h"
extern "C" void fn_800ACB24(char*);
extern "C" void fn_800ACE6C(char*);
extern "C" void fn_800AD504(char*);
extern "C" void fn_800AC850(char* p) { switch (PORT_F(S32, p, 0x414)) { case 1: fn_800ACB24(p); break; case 2: fn_800ACE6C(p); break; case 11: fn_800AD504(p); break; } }
