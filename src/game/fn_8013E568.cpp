#include "port/types.h"
struct Q { S32 a, b; };
extern "C" Q lbl_80361AC4[];
extern "C" Q lbl_80361ACC[];
extern "C" char lbl_8036D2A8[];
extern "C" char lbl_8036D3B8[];
extern "C" char lbl_8036D3A0[];
extern "C" void fn_8013DBD8(char*, int, int);
extern "C" char* fn_8013E568(char* p, int a, int b) { fn_8013DBD8(p, a, b); Q q = lbl_80361AC4[0]; PORT_F(GP(char), p, 4) = lbl_8036D2A8; char* s = p + 0x110; PORT_F(GP(char), s, 0) = lbl_8036D3B8; PORT_F(Q, s, 8) = q; PORT_F(GP(char), s, 4) = p; Q r = lbl_80361ACC[0]; char* t = p + 0x120; PORT_F(GP(char), t, 0) = lbl_8036D3A0; PORT_F(Q, t, 8) = r; PORT_F(GP(char), t, 4) = p; PORT_F(S32, p, 0x130) = -1; return p; }
