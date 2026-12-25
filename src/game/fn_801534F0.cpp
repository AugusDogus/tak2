#include "port/types.h"
#include "game/vtab.h"
struct M { char pad[0xc]; VS4(a) virtual int F(); };
extern "C" GP(char) gCameraMgr;
extern "C" void fn_80153B50(char*);
extern "C" void SfxLoop_Stop(char*);
extern "C" int ParticleEmitter_Kill(char*);
extern "C" char* CameraList_Find(char*, int);
extern "C" void fn_800FE834(char*, int, float);
extern "C" void fn_800FED0C(char*, int);
extern "C" void fn_8010F520(char*, int);
extern "C" void fn_801534F0(char* p) { fn_80153B50(p); SfxLoop_Stop(p + 0x54); if (PORT_F(GP(char), p, 0x3c)) { ParticleEmitter_Kill(PORT_F(GP(char), p, 0x3c)); PORT_F(S32, p, 0x3c) = 0; } if (PORT_F(GP(char), p, 0x40)) { ParticleEmitter_Kill(PORT_F(GP(char), p, 0x40)); PORT_F(S32, p, 0x40) = 0; } M* m = PORT_F(GP(M), PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bc4), 0x80); int r; if (!m) r = 0; else r = m->F(); if (r == 10) { char* t = CameraList_Find(gCameraMgr + 0x70, 10); fn_800FE834(t, 0, PORT_F(F32, p, 0x1c)); fn_800FED0C(t, 1); } fn_8010F520(PORT_F(GP(char), p, 0), 0); PORT_F(S32, PORT_F(GP(char), p, 0), 0x28) = 0; }
