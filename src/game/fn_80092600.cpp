#include "port/types.h"
extern "C" U32 lbl_80405BDC;
extern "C" U32 lbl_80405BF0;
extern "C" U32 lbl_80405BE4;
extern "C" U32 lbl_80405BCC;
extern "C" void fn_8020B34C(char*);
extern "C" void fn_801E3D78(char*, int);
extern "C" void fn_80092600(char* p) { U32 t[6]; PORT_F(S32, p, 0x128) = 0; PORT_F(U32, p, 0x10) |= lbl_80405BDC; U32 m = lbl_80405BF0 | lbl_80405BE4; U32 a = lbl_80405BCC; U32 r = a & m; t[0] = a; PORT_F(U32, p, 0x37c) = r; t[4] = m; t[6 - 0] ; t[2] = r; fn_8020B34C(p); fn_801E3D78(p, 0); }
