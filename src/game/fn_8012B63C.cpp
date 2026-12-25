#include "port/types.h"
extern "C" GP(char) gGame;
extern "C" GP(char) gWorld;
extern "C" float fn_80182684(char*, int);
extern "C" int Sfx_Play2D(const char*, float, int, float);
extern "C" void CGameMgr_ShowHint(char*, int, float, int);
extern "C" int fn_8006D5D8(char*, const char*, int);
extern "C" void fn_8012BF38(char*);
extern "C" void fn_8012B63C(char* p) { char* o = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8); float t = fn_80182684(o, 0x14); if (t < PORT_F(F32, PORT_F(GP(char), o, 0x1a8) + PORT_F(S32, o, 0x1c8) * 0xc, 8)) { Sfx_Play2D("buzzer", 1.0f, 0, 0.0f); CGameMgr_ShowHint(gGame + 0x516c, 0xc, 2.0f, 1); fn_8006D5D8(gWorld, "GENP010", 4); } else fn_8012BF38(p); }
