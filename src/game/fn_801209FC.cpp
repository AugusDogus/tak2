#include "port/types.h"
extern "C" char gEvents[];
extern "C" F32 lbl_8036081C[];
extern "C" F32 lbl_803D527C[];
extern "C" char* fn_8012A2F0(char*);
extern "C" void CEventDispatcher_Send(char*, int, int, char*, char*);
extern "C" char* CAvatar_GetMount(char*);
extern "C" void fn_8011F860(char*);
extern "C" void fn_801209FC(char* p) { char* q = PORT_F(GP(char), p, 0xf0); if (!PORT_F(S32, q, 0x538)) return; CEventDispatcher_Send(gEvents, 0x20018, 0, p, fn_8012A2F0(q)); if (!CAvatar_GetMount(PORT_F(GP(char), p, 0xf0))) return; if (PORT_F(S32, CAvatar_GetMount(PORT_F(GP(char), p, 0xf0)), 0x1fc) != 0x1a) return; if (!(lbl_803D527C[0] < PORT_F(F32, p, 0x1a0) + lbl_8036081C[0])) fn_8011F860(p); }
