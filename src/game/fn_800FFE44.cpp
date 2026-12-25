#include "port/types.h"
extern "C" const F32 lbl_8035EF94[];
extern "C" const F32 lbl_8035EF98[];
extern "C" char SidePathCamera__vtable[];
extern "C" char* SidePathCamera__ctor(char* p) { PORT_F(GP(char), p, 0xc) = SidePathCamera__vtable; PORT_F(F32, p, 0x10) = lbl_8035EF94[0]; PORT_F(F32, p, 0x14) = lbl_8035EF98[0]; PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; PORT_F(S32, p, 8) = 0; PORT_F(S32, p, 0x34) = 0; PORT_F(S32, p, 0x18) = 0; PORT_F(S32, p, 0x1c) = 0; return p; }
