#include "port/types.h"
extern "C" void fn_800C1CC4(char*);
extern "C" void fn_800C1CA0(char*);
extern "C" void fn_800C1C7C(char*);
extern "C" void fn_800C1C58(char*);
extern "C" void fn_800C1D88(char*);
extern "C" void fn_800C1BE0(char* p) { switch (PORT_F(S32, p, 0x824)) { case 1: fn_800C1CC4(p); break; case 8: fn_800C1CA0(p); break; case 9: fn_800C1C7C(p); break; case 10: fn_800C1C58(p); break; case 6: fn_800C1D88(p); break; } }
