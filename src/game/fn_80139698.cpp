#include "port/types.h"
struct P3 { F32 x, y, z; };
extern "C" GP(char) lbl_803A30D8[];
extern "C" S32 fn_80140F58(char*, int);
extern "C" int ParticleEffect_Spawn(char*, P3*, int, int, int, float, float, int, float, float, int, int, int, int);
extern "C" void SlideParticle(char* s) { S32 surf = fn_80140F58(s + 0x128, PORT_F(S32, s, 0x282c)); char* pl = PORT_F(GP(char), s, 0); char* e = lbl_803A30D8[surf]; P3 v = *(P3*)(pl + 0x34); if (e) ParticleEffect_Spawn(e, &v, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, PORT_F(F32, pl, 0xc8), 0, -1, 0, 0); }
