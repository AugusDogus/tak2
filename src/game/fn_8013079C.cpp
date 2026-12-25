#include "port/types.h"
extern "C" GP(char) gGame;
extern "C" F32 lbl_80361604[];
extern "C" void CGameMgr_ShowHint(char*, int, float, int);
extern "C" int fn_8011B8B0(char*, int);
extern "C" void fn_8013079C(char* p) { CGameMgr_ShowHint(gGame + 0x516c, 0, lbl_80361604[0], 0); fn_8011B8B0(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0); PORT_F(GP(char), p, 0x63c) = p + 0xac8; }
