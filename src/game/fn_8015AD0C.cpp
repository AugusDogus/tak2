#include "port/types.h"
extern "C" F32 lbl_80364A0C[];
extern "C" void fn_80136478(char*);
extern "C" void fn_801550F8(char*, float);
extern "C" void fn_8015ADD0(char*);
extern "C" void fn_8015AD0C(char* p) { fn_80136478(PORT_F(GP(char), p, 0xf0)); fn_801550F8(p + 0x110, lbl_80364A0C[0]); fn_8015ADD0(p); }
