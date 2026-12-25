#include "port/types.h"
extern "C" F32 lbl_8035D418[];
extern "C" F32 lbl_8035D41C[];
extern "C" F32 lbl_8035D420[];
extern "C" char lbl_8035D40C[];
extern "C" void fn_80115880(char*, float);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int Sound__Play3DWithSourceAndVolumePitch(char*, char*, float, float, int);
extern "C" void fn_8020B464(char*, int, int, int);
extern "C" void fn_800DE0C4(char* p, int m, int a, int b) { switch (m) { case 0x1002c: PORT_F(S32, p, 0x894) = 1; break; case 0x2000f: if (PORT_F(S32, p, 0x890)) { fn_80115880(PORT_F(GP(char), p, 0x8c0), lbl_8035D418[0]); char* g = PORT_F(GP(char), p, 0x8c0); if (PORT_F(S32, g, 0x210) <= 2) { CAvatar_StartAnimation(g, 0x6e00, 1, 1, 0, 1); Sound__Play3DWithSourceAndVolumePitch(lbl_8035D40C, PORT_F(GP(char), p, 0x8c0) + 0x34, lbl_8035D41C[0], lbl_8035D420[0], 0); } } break; default: fn_8020B464(p, m, a, b); break; } }
