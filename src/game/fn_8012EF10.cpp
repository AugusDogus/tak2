#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" void fn_8012F8C4(char*);
extern "C" void fn_8012F8C8(char*);
extern "C" void fn_8012F910(char*);
extern "C" void fn_8012F958(char*);
extern "C" void fn_8012EF10(char* p) { switch (PORT_F(S32, lbl_80404EDC, 0x54b8)) { case 1: fn_8012F8C4(p); break; case 2: fn_8012F8C8(p); break; case 4: fn_8012F910(p); break; case 8: fn_8012F958(p); break; case 0: default: break; } }
