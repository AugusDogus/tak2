#include "port/types.h"
extern "C" int ParticleEmitter_Kill(char*);
extern "C" int fn_800EA37C(char* p, int f) { if (PORT_F(GP(char), p, 0x22c)) delete PORT_F(GP(char), p, 0x22c); if (PORT_F(GP(char), p, 0x230)) ParticleEmitter_Kill(PORT_F(GP(char), p, 0x230)); if (PORT_F(GP(char), p, 0x234)) ParticleEmitter_Kill(PORT_F(GP(char), p, 0x234)); if (PORT_F(GP(char), p, 0x238)) ParticleEmitter_Kill(PORT_F(GP(char), p, 0x238)); if (f & 1) delete p; }
