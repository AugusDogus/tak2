#include "port/types.h"
extern "C" char lbl_80365D04[];
extern "C" void SfxLoop_Stop(char*);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int fn_801C0BA4(char*, char*, int);
extern "C" char* CameraList_Find(char*, int);
extern "C" void fn_80106A3C(char*);
extern "C" void fn_80176980(char* p) { S32* st = (S32*)(p + 0xa5c); if (*st == 2) { *st = 3; st[1] = 0; SfxLoop_Stop(p + 0x988); CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x2009, 0, 0, 0, 1); } SfxLoop_Stop(p + 0x978); SfxLoop_Stop(p + 0x97c); SfxLoop_Stop(p + 0x980); fn_801C0BA4(lbl_80365D04, PORT_F(GP(char), p, 0), 0); fn_80106A3C(CameraList_Find(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bc4) + 0x70, 0xe)); }
