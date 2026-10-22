#include "port/types.h"
extern "C" void fn_800ACE00(char*, int);
extern "C" void fn_800AD4C8(char*, int);
extern "C" void fn_800AD5B8(char*, int);
extern "C" void fn_800AC7F0(char* p, int x) { int s = PORT_F(S32, p, 0x414); PORT_F(S32, p, 0x418) = 0; switch (s) { case 1: fn_800ACE00(p, x); break; case 10: fn_800AD4C8(p, x); break; case 11: fn_800AD5B8(p, x); break; } }
