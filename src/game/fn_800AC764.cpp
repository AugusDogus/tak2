#include "port/types.h"
extern "C" void fn_800ACC68(char*, int);
extern "C" void fn_800ACFC4(char*, int);
extern "C" void fn_800AD47C(char*, int);
extern "C" void fn_800AD56C(char*, int);
extern "C" void fn_800AC764(char* p, int x) { switch (PORT_F(S32, p, 0x414)) { case 1: fn_800ACC68(p, x); break; case 2: fn_800ACFC4(p, x); break; case 10: fn_800AD47C(p, x); break; case 11: fn_800AD56C(p, x); break; } PORT_F(S32, p, 0x418) = 1; }
