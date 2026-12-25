#include "port/types.h"
extern "C" int ParticleEmitter_Kill(char*);
extern "C" char* ParticleEmitter_Create(int, char*, char*, int, int, int, int, int, int);
extern "C" void fn_8009BD6C(char* p, int a) { char* q = PORT_F(GP(char), p, 0x5ec); if (q) { ParticleEmitter_Kill(q); PORT_F(S32, p, 0x5ec) = 0; } PORT_F(GP(char), p, 0x5ec) = ParticleEmitter_Create(a, p + 0x34, p + 0x64, 0, 0, 0, 0, 0, -1); }
