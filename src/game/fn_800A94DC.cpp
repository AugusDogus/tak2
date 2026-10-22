#include "port/types.h"
extern "C" F32 lbl_8035ACE8[];
extern "C" void fn_8023BFA4(char*);
extern "C" void fn_800A94DC(char* p) { fn_8023BFA4(p); PORT_F(F32, p, 0x45c) = lbl_8035ACE8[0]; }
