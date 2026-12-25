#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(F32*); };
extern "C" int ParticleEmitter_Kill(char*);
extern "C" void fn_80156A58(char* p) { if (PORT_F(GP(char), p, 0x134)) ParticleEmitter_Kill(PORT_F(GP(char), p, 0x134)); float a = PORT_F(F32, p, 0x140); float b = PORT_F(F32, p, 0x14c); PORT_F(F32, p, 0x124) = a; float q = (a - b) / (PORT_F(F32, p, 0x144) - b); V* o = PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3fc); F32 t = q; o->F(&t); }
