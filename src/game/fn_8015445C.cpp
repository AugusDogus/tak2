#include "port/types.h"
struct Q { S32 a, b; };
extern "C" Q lbl_80364198[];
extern "C" Q lbl_803641A0[];
extern "C" char lbl_8036E418[];
extern "C" char lbl_8036E520[];
extern "C" char lbl_8036E508[];
extern "C" void fn_80119EA8(char*);
extern "C" char* fn_8015445C(char* p, int a, int b) { PORT_F(S32, p, 0) = a; PORT_F(GP(char), p, 4) = lbl_8036E418; PORT_F(S32, p, 8) = b; fn_80119EA8(p + 0xc); Q q = lbl_80364198[0]; PORT_F(GP(char), p, 0xf4) = lbl_8036E520; char* s = p + 0xf4; PORT_F(Q, s, 8) = q; PORT_F(GP(char), s, 4) = p; char* t = p + 0x104; Q r = lbl_803641A0[0]; PORT_F(GP(char), p, 0x104) = lbl_8036E508; PORT_F(Q, t, 8) = r; PORT_F(GP(char), t, 4) = p; return p; }
