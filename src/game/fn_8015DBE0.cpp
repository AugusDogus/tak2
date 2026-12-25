#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(char*); };
extern "C" int fn_80086358(char*, int);
extern "C" void fn_8015DD10(char*, int);
extern "C" int ParticleEmitter_Kill(char*);
extern "C" void fn_8015DBE0(char* p) { int one = 1; PORT_F(U8, PORT_F(GP(char), p, 0), 0x6330) = PORT_F(U8, p, 0x1d1); PORT_F(U8, PORT_F(GP(char), p, 0), 0x632f) = PORT_F(U8, p, 0x1d0); U8 a = PORT_F(U8, p, 0x1d2), b = PORT_F(U8, p, 0x1d3); char* q = PORT_F(GP(char), p, 0xf0); PORT_F(U8, q, 0x28e0) = a; PORT_F(U8, q, 0x28e1) = b;  char* h = PORT_F(GP(char), p, 0); char* h2 = h + 0x5bfc; fn_80086358(h + 0x5c4c, 0x6a); PORT_F(S32, h2, 0x3a4) = one; PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x2800) = 0.0f; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3fc)->F(p + 0x1b0); fn_8015DD10(p, 0); if (PORT_F(S32, p, 0x1c4) < 0) PORT_F(U32, p, 0x1c4) &= 0x7fffffff; if (PORT_F(GP(char), p, 0x1cc)) { ParticleEmitter_Kill(PORT_F(GP(char), p, 0x1cc)); PORT_F(S32, p, 0x1cc) = 0; } }
