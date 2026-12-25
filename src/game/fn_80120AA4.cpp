#include "port/types.h"
extern "C" char gEvents[];
extern "C" F32 lbl_80360820[];
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" char* fn_8012A2F0(char*);
extern "C" char* CAvatar_GetMount(char*);
extern "C" void CEventDispatcher_Send(char*, int, int, char*, char*);
extern "C" void fn_80120AA4(char* p) { char* q = PORT_F(GP(char), p, 0xf0); if (!PORT_F(S32, q, 0x538)) return; if (PORT_F(S32, p, 0x194)) { int k = (S16)ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if ((k & ~0xff) == 0x2b00) return; PORT_F(F32, p, 0x188) = lbl_80360820[0]; CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x2b00, 1, 1, 0, 1); PORT_F(S32, p, 0x190) = 1; CEventDispatcher_Send(gEvents, 0x2006c, 0, p, fn_8012A2F0(PORT_F(GP(char), p, 0xf0))); if (CAvatar_GetMount(PORT_F(GP(char), p, 0xf0)) && PORT_F(S32, CAvatar_GetMount(PORT_F(GP(char), p, 0xf0)), 0x1fc) == 0x1a) PORT_F(S32, p, 0x190) = 0; } else CEventDispatcher_Send(gEvents, 0x2006c, 0, p, fn_8012A2F0(q)); }
