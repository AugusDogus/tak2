#include "port/types.h"
extern "C" char lbl_8035BB20[];
extern "C" char lbl_8035BE70[];
extern "C" int CActor_GetBoneMatrixAlt(char*, char*);
extern "C" int ParticleEffect_Spawn(char*, char*, int, int, int, float, float, int, float, float, int, int, int, int);
extern "C" void fn_8023BD50(char*, int, int);
extern "C" void fn_800B5FD8(char* p) { int z = PORT_F(S32, p, 0x874); if (z) return; int b = CActor_GetBoneMatrixAlt(p, lbl_8035BB20); ParticleEffect_Spawn(lbl_8035BE70, p + 0x34, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, z, z); fn_8023BD50(p, b, 1); PORT_F(S32, p, 0x874) = 1; }
