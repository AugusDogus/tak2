#include "port/types.h"
extern "C" const F32 lbl_8035F468[];
extern "C" U32 lbl_803C5C5C[];
extern "C" U32 kClass_40000000[];
extern "C" void fn_80108950(char*, char*, int);
extern "C" void fn_80108BC0(char*, char*, int);
extern "C" void fn_8010817C(char* p, char* l, int f) { if (f) PORT_F(F32, p, 0x20) = lbl_8035F468[0]; else { PORT_F(S32, p, 0x1c) = f; PORT_F(F32, p, 0xc) = lbl_8035F468[0]; } for (char* o = PORT_F(GP(char), l, 0x14); o; o = PORT_F(GP(char), o, 0x28)) { U32 t = PORT_F(U32, PORT_F(GP(char), o, 0x18), 0); if ((t & lbl_803C5C5C[1]) == lbl_803C5C5C[0]) fn_80108950(p, o, f); else if ((t & kClass_40000000[1]) == kClass_40000000[0]) fn_80108BC0(p, o, f); } }
