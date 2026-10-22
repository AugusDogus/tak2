#include "port/types.h"
extern "C" const F32 lbl_8035DA18[];
extern "C" const F32 lbl_8035DA1C[];
extern "C" int fn_800862D4(char*, int);
extern "C" void fn_80086358(char*, int);
extern "C" void fn_800E7118(char* p) { char* q = p + 0x2908; PORT_F(S32, p, 0x2bc8) = 1; PORT_F(F32, p, 0x2bcc) = lbl_8035DA18[0]; PORT_F(F32, p, 0x2bd0) = lbl_8035DA1C[0]; PORT_F(S32, p, 0x2bc4) = 0; fn_800862D4(q, 0x3d); fn_80086358(q, 0x3d); PORT_F(U32, p, 0x108) |= 0x40000000; }
