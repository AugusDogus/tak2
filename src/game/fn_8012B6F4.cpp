#include "port/types.h"
extern "C" GP(char) gGame;
extern "C" GP(char) gWorld;
extern "C" float fn_80182684(char*, int);
extern "C" int Sfx_Play2D(const char*, float, int, float);
extern "C" void CGameMgr_ShowHint(char*, int, float, int);
extern "C" int fn_8006D5D8(char*, const char*, int);
extern "C" void fn_8012BF34(char*);
extern "C" void fn_8012B6F4(char* p) { float k = 1.0f; if (fn_80182684(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0x14) < k) { Sfx_Play2D("buzzer", k, 0, 0.0f); CGameMgr_ShowHint(gGame + 0x516c, 0xc, 2.0f, 1); fn_8006D5D8(gWorld, "GENP010", 4); } else fn_8012BF34(p); }
