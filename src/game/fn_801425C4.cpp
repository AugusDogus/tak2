#include "port/types.h"
extern "C" void fn_8010F194(char*, char*);
extern "C" void SheepWearShrinkDave(char*);
extern "C" int fn_801425BC(char*);
extern "C" int fn_801425C4(char* p, char* rec, int save) { if (save) { PORT_F(S32, rec, 4) = PORT_F(S32, p, 0x134); PORT_F(F32, rec, 8) = PORT_F(F32, p, 0x138); } else { PORT_F(S32, p, 0x134) = PORT_F(S32, rec, 4); PORT_F(F32, p, 0x138) = PORT_F(F32, rec, 8); fn_8010F194(PORT_F(GP(char), p, 0), p + 8); U32 f = PORT_F(U32, p, 0x134); if (f & 8) { PORT_F(U32, p, 0x134) = f & ~8; SheepWearShrinkDave(p); } } return fn_801425BC(p); }
