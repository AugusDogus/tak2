#include "port/types.h"
struct Q { S32 a, b; };
extern "C" Q lbl_80364A10[];
extern "C" char lbl_8036D970[];
extern "C" char lbl_8036DA68[];
extern "C" void fn_8013DBD8(char*, int, int);
extern "C" char* fn_8015AE54(char* p, int a, int b) { fn_8013DBD8(p, a, b); Q q = lbl_80364A10[0]; PORT_F(GP(char), p, 4) = lbl_8036D970; char* s = p + 0x110; PORT_F(GP(char), s, 0) = lbl_8036DA68; PORT_F(Q, s, 8) = q; PORT_F(GP(char), s, 4) = p; for (int i = 0; i < 0x20; i++) { } return p; }
