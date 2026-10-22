#include "port/types.h"
struct Q { S32 a, b; };
extern "C" char lbl_8036E0E8[];
extern "C" char lbl_80345CF0[];
extern "C" Q lbl_80361A98[];
extern "C" F32 lbl_80361AA0[];
extern "C" void fn_80119EA8(char*);
extern "C" char* fn_8013DBD8(char* p, int a, int b) { PORT_F(GP(char), p, 4) = lbl_8036E0E8; PORT_F(S32, p, 0) = a; fn_80119EA8(p + 8); Q q = lbl_80361A98[0]; PORT_F(S32, p, 0xf0) = b; char* s = p + 0xf4; PORT_F(GP(char), s, 0) = lbl_80345CF0; PORT_F(Q, s, 8) = q; PORT_F(GP(char), s, 4) = p; PORT_F(F32, p, 0x10c) = lbl_80361AA0[0]; return p; }
