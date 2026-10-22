#include "port/types.h"
struct P8 { S32 a, b; };
extern "C" P8 lbl_8035F490;
extern "C" char lbl_8036D5F8[];
extern "C" char lbl_8036D4E0[];
extern "C" char lbl_8036D610[];
extern "C" char lbl_8036D5D8[];
extern "C" char* fn_8013DBD8(char*, int, int);
extern "C" void fn_80154C30(char*, int, char*);
extern "C" char* fn_8010936C(char* p, int a, char* c) { fn_8013DBD8(p, a, (int)PORT_ADDR(c)); PORT_F(GP(char), p, 0x110) = lbl_8036D5F8; PORT_F(GP(char), p, 4) = lbl_8036D4E0; char* s = p + 0x110; PORT_F(P8, s, 8) = lbl_8035F490; PORT_F(GP(char), s, 4) = p; char* t = p + 0x120; PORT_F(GP(char), t, 4) = lbl_8036D610; PORT_F(S32, p, 0x120) = 0; PORT_F(GP(char), t, 4) = lbl_8036D5D8; PORT_F(S32, t, 0xc) = 0; PORT_F(S32, t, 0x10) = 0; PORT_F(S32, t, 8) = 0; fn_80154C30(p + 0x14c, a, p + 8); return p; }
