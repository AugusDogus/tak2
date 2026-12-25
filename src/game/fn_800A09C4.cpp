#include "port/types.h"
extern "C" int ParticleEmitter_Create(int, char*, int, int, int, int, int, int, int);
extern "C" int fn_800A09C4(char* p, int a) { PORT_F(S32, p, 0x36c) = ParticleEmitter_Create(a, p + 0x34, 0, 0, 0, 0, 0, 0, -1); }
