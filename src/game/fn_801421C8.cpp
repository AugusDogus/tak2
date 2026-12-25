#include "port/types.h"
#include "game/vtab.h"
struct M { char pad[0xc]; VS4(a) virtual int F(); };
extern "C" char gEvents[];
extern "C" F32 lbl_80362F98[];
extern "C" char* CameraList_Find(char*, int);
extern "C" void fn_800FE714(char*, int, float, float);
extern "C" void CEventDispatcher_Send(char*, int, int, char*, int);
extern "C" void SheepIsOn(char* p) { PORT_F(U32, p, 0x134) |= 4; char* o = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bc4); M* m = PORT_F(GP(M), o, 0x80); int r; if (!m) r = 0; else r = m->F(); if (r == 10) fn_800FE714(CameraList_Find(o + 0x70, 10), 0, PORT_F(F32, p, 0x138), lbl_80362F98[0]); char* g = PORT_F(GP(char), p, 0); CEventDispatcher_Send(gEvents, 0x800a6, PORT_F(S32, g, 0x6364), g, 0); }
