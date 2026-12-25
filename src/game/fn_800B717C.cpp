#include "port/types.h"
extern "C" F32 lbl_8035BF98[];
extern "C" const F32 lbl_8035BF9C[];
extern "C" int ParticleEmitter_Kill(char*);
extern "C" void fn_800D0A18(char*, int, char*, char*);
extern "C" void CEnemy_SetState(char*, int);
extern "C" void fn_800B717C(char* p) { int s = PORT_F(S32, p, 0x928); if (s == 0x1a) return; if (s == 5) return; if (PORT_F(GP(char), p, 0x8e0)) { ParticleEmitter_Kill(PORT_F(GP(char), p, 0x8e0)); PORT_F(S32, p, 0x8e0) = 0; } fn_800D0A18(p, 3, p + 0xa6c, p + 0xa60); switch (PORT_F(S32, p, 0x824)) { case 7: case 8: { float t = PORT_F(F32, p, 0x830) - lbl_8035BF98[0]; PORT_F(F32, p, 0x830) = t; if (!(t > lbl_8035BF9C[0])) CEnemy_SetState(p, 5); break; } default: CEnemy_SetState(p, 0x1a); break; } }
