#include "port/types.h"
extern "C" const F32 lbl_8035F190[];
extern "C" const F32 lbl_8035F194[];
extern "C" const F32 lbl_8035F198[];
extern "C" char lbl_8036EA28[];
extern "C" char lbl_8036E9E8[];
extern "C" void fn_80210EEC(char*);
extern "C" void fn_801CA3F4(char*);
extern "C" void fn_802118D4(char*, float);
extern "C" char* fn_80100E6C(char* p) { fn_80210EEC(p); fn_801CA3F4(p + 0x12c); float a = lbl_8035F194[0], b = lbl_8035F190[0]; PORT_F(GP(char), p, 0x144) = lbl_8036EA28; PORT_F(GP(char), p, 0xc) = lbl_8036E9E8; PORT_F(S32, p, 0x15c) = 0; PORT_F(F32, p, 0x168) = a; PORT_F(F32, p, 0x184) = b; PORT_F(S32, p, 0x194) = 1; PORT_F(S32, p, 0x148) = 0; PORT_F(S32, p, 0x14c) = 0; PORT_F(S32, p, 0x150) = 0; PORT_F(S32, p, 0x158) = 0; PORT_F(F32, p, 0x160) = b; PORT_F(F32, p, 0x164) = b; PORT_F(F32, p, 0x17c) = b; fn_802118D4(p, lbl_8035F198[0]); return p; }
