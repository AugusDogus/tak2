#include "port/types.h"
extern "C" const F32 lbl_80364B84[]; extern "C" const F32 lbl_80364B88[];
extern "C" char lbl_80364428[]; extern "C" char lbl_80364B74[];
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" char* ParticleEmitter_Create(char*, char*, char*, int, int, int, int, int, int);
extern "C" void fn_8015CBF4(char* p) { if (PORT_F(S32, p, 0x1c4) < 0) { PORT_F(U32, p, 0x1c4) &= 0x7fffffff; PORT_F(F32, p, 0x1bc) = lbl_80364B84[0]; } CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80364428, 1, 0); float v = PORT_F(F32, p, 0x1a8); if (!(v > lbl_80364B84[0])) PORT_F(F32, p, 0x1a8) = PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x5fc); else { char* q = PORT_F(GP(char), p, 0xf0) + 0x128; float n = v + PORT_F(F32, q, 0x4d4); PORT_F(F32, p, 0x1a8) = n; if (!(n < PORT_F(F32, q, 0x4dc) * lbl_80364B88[0]) && !PORT_F(S32, p, 0x1cc)) { char* g = PORT_F(GP(char), p, 0); PORT_F(GP(char), p, 0x1cc) = ParticleEmitter_Create(lbl_80364B74, g + 0x34, g + 0x64, 0, 0, 0, 0, 0, -1); } } if (PORT_F(F32, p, 0x1a8) > PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x604)) PORT_F(F32, p, 0x1a8) = PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x604); }
