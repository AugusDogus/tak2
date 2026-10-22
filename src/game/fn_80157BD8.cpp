#include "port/types.h"
extern "C" const F32 lbl_803647C8[];
extern "C" char lbl_8036D630[];
extern "C" void fn_8013DBD8(char*, int, int);
extern "C" char* fn_80157BD8(char* p, int a, int b) { fn_8013DBD8(p, a, b);
PORT_F(GP(char), p, 4) = lbl_8036D630; PORT_F(S32, p, 0x114) = 0; PORT_F(S32, p, 0x11c) = 0; PORT_F(F32, p, 0x110) = lbl_803647C8[0];
return p; }
