#include "port/types.h"
extern "C" const F32 lbl_8035F16C[];
extern "C" char TakFirstPersonCamera__vtable[];
extern "C" int fn_80215EE4(char*);
extern "C" char* TakFirstPersonCamera__ctor(char* p) { fn_80215EE4(p); PORT_F(GP(char), p, 0xc) = TakFirstPersonCamera__vtable; PORT_F(S32, p, 0x34) = 0; PORT_F(F32, p, 0x38) = lbl_8035F16C[0]; return p; }
