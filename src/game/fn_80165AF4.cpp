#include "port/types.h"
extern "C" char lbl_8036B060[];
extern "C" char lbl_8036D610[];
extern "C" char lbl_8036B128[];
extern "C" char lbl_8036B108[];
extern "C" void fn_800DA920(char*, int, int);
extern "C" void fn_801691C0(char*, int, char*);
extern "C" char* fn_80165AF4(char* p, int a) { PORT_F(S32, p, 0) = a; PORT_F(GP(char), p, 4) = lbl_8036B060; fn_800DA920(p + 8, a, 0); fn_801691C0(p + 0x134, a, p); char* t = p + 0x2dc; PORT_F(GP(char), t, 4) = lbl_8036D610; PORT_F(S32, p, 0x2dc) = 0; PORT_F(GP(char), t, 4) = lbl_8036B128; PORT_F(S32, p, 0x2f4) = 0; PORT_F(S32, t, 8) = 0; PORT_F(S32, t, 0xc) = 0; PORT_F(S32, t, 0x10) = 0; t = p + 0x334; PORT_F(GP(char), t, 4) = lbl_8036D610; PORT_F(S32, p, 0x334) = 0; PORT_F(S32, t, 0xc) = 0; PORT_F(S32, t, 0x10) = 0; PORT_F(GP(char), t, 4) = lbl_8036B108; PORT_F(S32, t, 8) = 0; PORT_F(S32, p, 0x34c) = 0; PORT_F(S32, p, 0x554) = 1; return p; }
