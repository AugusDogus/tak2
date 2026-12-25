#include "port/types.h"
struct M { S32 v, m; };
extern "C" M kClass_Missile[];
extern "C" GP(char) gActorMgr;
extern "C" F32 lbl_8035D2F0[];
extern "C" void CActor_MarkForDeath(char*, float);
extern "C" void fn_800D6E78(int id) { for (char* n = PORT_F(GP(char), gActorMgr, 0x2c); n; n = PORT_F(GP(char), n, 0x14)) { char* o = PORT_F(GP(char), n, 0); if ((PORT_F(S32, o, 0) & kClass_Missile[0].m) == kClass_Missile[0].v && PORT_F(S32, o, 0x374) == id) CActor_MarkForDeath(o, lbl_8035D2F0[0]); } }
