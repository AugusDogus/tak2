#include "port/types.h"
extern "C" F32 lbl_80364118[];
extern "C" char lbl_8036E398[];
extern "C" void fn_8015445C(char*, int, char*);
extern "C" char* fn_80152E44(char* p, int a) { PORT_F(GP(char), p, 4) = lbl_8036E398; PORT_F(S32, p, 0) = a; fn_8015445C(p + 0x58, a, p); float k = lbl_80364118[0]; PORT_F(S32, p, 0x54) = 0; PORT_F(F32, p, 0x18) = k; PORT_F(S32, p, 0xc) = 0; PORT_F(S32, p, 0x10) = 0; PORT_F(F32, p, 0x14) = k; PORT_F(S32, p, 0x3c) = 0; PORT_F(S32, p, 0x40) = 0; return p; }
