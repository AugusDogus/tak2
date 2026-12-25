#include "port/types.h"
extern "C" int ParticleEmitter_Kill(char*);
extern "C" void SfxLoop_Stop(char*);
extern "C" void fn_801195CC(char* p) { char* q = PORT_F(GP(char), p, 0x6528); if (q) { ParticleEmitter_Kill(q); PORT_F(S32, p, 0x6528) = 0; } if (PORT_F(S32, p, 0x652c)) SfxLoop_Stop(p + 0x652c); if (PORT_F(S32, p, 0x6530)) SfxLoop_Stop(p + 0x6530); }
