#include "port/types.h"
extern "C" char lbl_803666E0[];
extern "C" char lbl_803666C0[];
extern "C" char lbl_80366788[];
extern "C" const F32 lbl_8035D4AC[];
extern "C" const F32 lbl_8035D4B0[];
extern "C" int CSimple__ctor(char*);
extern "C" int fn_800DA920(char*, char*, char*);
extern "C" void fn_80169070(char*);
extern "C" char* fn_800DF2D0(char* p) { char* q = p + 0x530; CSimple__ctor(p); PORT_F(GP(char), p, 0x190) = lbl_803666E0; PORT_F(GP(char), p, 0x1ac) = lbl_803666C0; PORT_F(GP(char), p, 0x30) = lbl_80366788; fn_800DA920(p + 0x40c, p, q); fn_80169070(q); PORT_F(S32, q, 8) = 1; PORT_F(S32, q, 4) = 0; PORT_F(S32, p, 0x3f0) = 5; PORT_F(F32, p, 0x5dc) = lbl_8035D4AC[0]; PORT_F(F32, p, 0x5e0) = lbl_8035D4B0[0]; PORT_F(S32, p, 0x5e4) = 0; PORT_F(S32, p, 0x5e8) = 0; PORT_F(S32, p, 0x5ec) = 0; PORT_F(S32, p, 0x5f0) = 0; return p; }
