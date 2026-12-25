#include "port/types.h"
extern "C" GP(char) gGame;
extern "C" void fn_80155DCC(char*);
extern "C" char* CAvatar_GetMount(char*);
extern "C" char* CameraList_Find(char*, int);
extern "C" void fn_8010329C(char*);
extern "C" void fn_800FC350(char*);
extern "C" void fn_800557AC(char*);
extern "C" void fn_80155A4C(char* p) { if (PORT_F(S32, PORT_F(GP(char), p, 0), 0x210) > 2) fn_80155DCC(p); PORT_F(S32, PORT_F(GP(char), p, 0), 0x28) = 0; if (CAvatar_GetMount(PORT_F(GP(char), p, 0xf0))) { char* q = CAvatar_GetMount(PORT_F(GP(char), p, 0xf0)); PORT_F(S32, q, 0x374) = 0; PORT_F(S32, q, 0x28) = 0; PORT_F(S32, q, 0x378) = 0; } char* t = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bc4) + 0x70; char* r = CameraList_Find(t, 0xd); PORT_F(GP(char), r, 0x10) = PORT_F(GP(char), p, 0); fn_8010329C(r); fn_800FC350(CameraList_Find(t, 10)); fn_800557AC(gGame + 0x516c); }
