#include "port/types.h"
struct M { S32 v, m; };
extern "C" M lbl_803C5D9C[];
extern "C" GP(char) lbl_80405778;
extern "C" F32 lbl_8035D2F0[];
extern "C" void fn_8023AF58(char*, float);
extern "C" void fn_800D6E78(int id) { for (char* n = PORT_F(GP(char), lbl_80405778, 0x2c); n; n = PORT_F(GP(char), n, 0x14)) { char* o = PORT_F(GP(char), n, 0); if ((PORT_F(S32, o, 0) & lbl_803C5D9C[0].m) == lbl_803C5D9C[0].v && PORT_F(S32, o, 0x374) == id) fn_8023AF58(o, lbl_8035D2F0[0]); } }
