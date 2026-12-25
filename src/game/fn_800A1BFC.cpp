#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS3(b) virtual void F(int); };
extern "C" F32 lbl_8035A460[];
extern "C" F32 lbl_803D5278[];
extern "C" void fn_800A1250(char*);
extern "C" void CActor_MarkForDeath(char*, float);
extern "C" int ParticleEmitter_Kill(char*);
extern "C" void fn_801AFCF0(char*);
extern "C" void fn_800A1BFC(char* p) { fn_800A1250(p); if (!PORT_F(S32, p, 0x35c) && !(PORT_F(F32, p, 0x354) < lbl_8035A460[0])) PORT_F(F32, p, 0x354) = PORT_F(F32, p, 0x354) - lbl_803D5278[0]; S32 f = PORT_F(S32, p, 0x360); if (f) { float k = lbl_8035A460[0]; if (!(PORT_F(F32, p, 0x354) >= k)) { PORT_F(F32, p, 0x354) = k; ((V*)p)->F(1); CActor_MarkForDeath(p, k); } else PORT_F(F32, PORT_F(GP(char), p, 0x80), 0x8c) = PORT_F(F32, p, 0x354) / PORT_F(F32, p, 0x350); } else if (!(PORT_F(F32, p, 0x354) >= lbl_8035A460[0])) { PORT_F(S32, p, 0x360) = 1; PORT_F(F32, p, 0x354) = PORT_F(F32, p, 0x350); if (PORT_F(GP(char), p, 0x36c)) { ParticleEmitter_Kill(PORT_F(GP(char), p, 0x36c)); PORT_F(S32, p, 0x36c) = f; } } fn_801AFCF0(p); }
