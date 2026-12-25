#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS4(a) virtual int F(); };
extern "C" GP(char) gCameraMgr;
extern "C" char* CameraList_Find(char*, int);
extern "C" int fn_800FE9A8(char*);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void AvatarCheckCamNoY(char* p, int i) { int v; if (PORT_F(GP(V), gCameraMgr, 0x80)->F() == 10) v = fn_800FE9A8(CameraList_Find(gCameraMgr + 0x70, 10)); else v = 0; ts_PushInt(PORT_F(GP(char), p, 0x80), i, v); }
