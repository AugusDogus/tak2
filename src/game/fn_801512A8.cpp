#include "port/types.h"
struct Q { S32 a, b; };
extern "C" Q lbl_803640A8[];
extern "C" Q lbl_803640B0[];
extern "C" char lbl_8036D728[];
extern "C" char lbl_8036D820[];
extern "C" void fn_8013DBD8(char*, int, int);
extern "C" char* fn_801512A8(char* p, int a, int b) { fn_8013DBD8(p, a, b); Q q = lbl_803640A8[0]; PORT_F(GP(char), p, 4) = lbl_8036D728; char* s = p + 0x110; PORT_F(GP(char), s, 0) = lbl_8036D820; PORT_F(Q, s, 8) = q; PORT_F(GP(char), s, 4) = p; char* t = p + 0x120; Q r = lbl_803640B0[0]; PORT_F(GP(char), t, 0) = lbl_8036D820; PORT_F(Q, t, 8) = r; PORT_F(GP(char), t, 4) = p; return p; }
