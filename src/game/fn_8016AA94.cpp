#include "port/types.h"
extern "C" char* ParticleEmitter_Create(int, char*, int, int, int, int, int, int, int);
extern "C" int Emitter__Deactivate(char*);
extern "C" void fn_8016AA94(char* p, int a, char* q) { if (!PORT_F(S32, p, 4)) { char* h = ParticleEmitter_Create(a, q + 0x34, 0, 0, 0, 0, 0, 0, -1); PORT_F(GP(char), p, 4) = h; if (h) Emitter__Deactivate(h); } }
