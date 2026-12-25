#include "port/types.h"
extern "C" const F32 lbl_8035F244[];
extern "C" const F32 lbl_8035F248[];
extern "C" char UserCamera__vtable[];
extern "C" char* UserCamera__ctor(char* p) { PORT_F(GP(char), p, 0xc) = UserCamera__vtable; PORT_F(S32, p, 0x1c) = -1; PORT_F(F32, p, 0x58) = lbl_8035F244[0]; PORT_F(F32, p, 0x5c) = lbl_8035F248[0]; PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; PORT_F(S32, p, 8) = 0; PORT_F(S32, p, 0x10) = 0; PORT_F(S32, p, 0x18) = 0; PORT_F(S32, p, 0xd4) = 0; PORT_F(S32, p, 0xd8) = 0; PORT_F(S32, p, 0x14) = 0; return p; }
