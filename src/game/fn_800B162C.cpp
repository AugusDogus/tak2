#include "port/types.h"
extern "C" char lbl_803671C0[];
extern "C" char lbl_803671A0[];
extern "C" char lbl_803670D0[];
extern "C" char lbl_80367268[];
extern "C" const F32 lbl_8035B744[];
extern "C" void fn_801E4310(char*);
extern "C" char* fn_800B162C(char* p) { int z = 0; char* a = p + 0x5cc; fn_801E4310(p); int e = 8; PORT_F(GP(char), p, 0x190) = lbl_803671C0; PORT_F(GP(char), p, 0x1ac) = lbl_803671A0; PORT_F(GP(char), p, 0x4ac) = lbl_803670D0; PORT_F(GP(char), p, 0x30) = lbl_80367268; PORT_F(GP(char), p, 0x5cc) = (char*)operator new[](0x180); PORT_F(S32, a, 4) = 0; PORT_F(S32, a, 0xc) = e; PORT_F(S32, a, 0x14) = z; PORT_F(S32, a, 8) = e; PORT_F(S32, a, 0x10) = z; PORT_F(S32, p, 0x5e4) = 0x23; PORT_F(F32, p, 0x5e8) = lbl_8035B744[0]; return p; }
