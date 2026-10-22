#include "port/types.h"
struct Q { S32 a, b; };
extern "C" Q lbl_80364208[];
extern "C" char lbl_8036BA40[];
extern "C" char lbl_8036D610[];
extern "C" char lbl_8036BB48[];
extern "C" char lbl_8036BB30[];
extern "C" void fn_8012A4C8(char*, int, int);
extern "C" char* fn_80155534(char* p, int a, int b) { fn_8012A4C8(p, a, b); PORT_F(GP(char), p, 4) = lbl_8036BA40; char* s = p + 0xf8; PORT_F(GP(char), s, 4) = lbl_8036D610; PORT_F(S32, p, 0xf8) = 0; PORT_F(S32, s, 0xc) = 0; PORT_F(S32, s, 0x10) = 0; PORT_F(GP(char), s, 4) = lbl_8036BB48; PORT_F(S32, s, 8) = 0; Q q = lbl_80364208[0]; char* t = p + 0x114; PORT_F(GP(char), p, 0x114) = lbl_8036BB30; PORT_F(Q, t, 8) = q; PORT_F(GP(char), t, 4) = p; return p; }
