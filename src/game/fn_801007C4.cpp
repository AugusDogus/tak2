#include "port/types.h"
extern "C" const F32 lbl_8035F16C[];
extern "C" char lbl_8036EA80[];
extern "C" void fn_80215EE4(char*);
extern "C" char* fn_801007C4(char* p) { fn_80215EE4(p); PORT_F(GP(char), p, 0xc) = lbl_8036EA80; PORT_F(S32, p, 0x34) = 0; PORT_F(F32, p, 0x38) = lbl_8035F16C[0]; return p; }
