#include "port/types.h"
extern "C" char lbl_803D613C[];
extern "C" char gEvents[];
extern "C" F32 lbl_80364A58[];
extern "C" GP(char) gGame;
extern "C" void fn_8008D7F0(char*, char*);
extern "C" void CEventDispatcher_Send(char*, int, int, int, int);
extern "C" void CGameMgr_ShowHint(char*, int, float, int);
extern "C" void fn_8015B394(char* p) { char* q = PORT_F(GP(char), p, 0x120); if (q) { PORT_F(S32, p, 0x120) = 0; fn_8008D7F0(q, lbl_803D613C); } CEventDispatcher_Send(gEvents, 0x800fc, 0, 0, 0); CGameMgr_ShowHint(gGame + 0x516c, 0, lbl_80364A58[0], 0); char* t = PORT_F(GP(char), p, 0) + 0x22c; PORT_F(F32, t, 0x20) = PORT_F(F32, t, 0xc); char* o = PORT_F(GP(char), p, 0); PORT_F(GP(char), o, 0x25c) = o + 0x234; }
