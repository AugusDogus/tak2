#include "port/types.h"
extern "C" GP(char) gGame;
extern "C" F32 lbl_80361610[];
extern "C" void fn_80086FA8(int, char*);
extern "C" void CGameMgr_ShowHint(char*, int, float, int);
extern "C" void fn_80130A80(char*);
extern "C" void fn_80130BE4(char* p) { char* q = PORT_F(GP(char), p, 0); fn_80086FA8(PORT_F(S32, q, 0x64dc), q); CGameMgr_ShowHint(gGame + 0x516c, 0, lbl_80361610[0], 0); fn_80130A80(p); }
