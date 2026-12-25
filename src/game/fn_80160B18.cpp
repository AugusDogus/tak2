#include "port/types.h"
extern "C" const F32 lbl_80364D30[]; extern "C" const F32 lbl_80364D34[];
extern "C" char lbl_80364770[]; extern "C" char lbl_80364B74[];
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" char* ParticleEmitter_Create(char*, char*, char*, int, int, int, int, int, int);
extern "C" void fn_80160B18(char* p) { if (PORT_F(S32, p, 0x1f8)) { PORT_F(S32, p, 0x1f8) = 0; PORT_F(F32, p, 0x1f0) = lbl_80364D30[0]; } CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80364770, 1, 0); float v = PORT_F(F32, p, 0x1dc); if (!(v > lbl_80364D30[0])) PORT_F(F32, p, 0x1dc) = PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x5fc); else { char* q = PORT_F(GP(char), p, 0xf0) + 0x128; float n = v + PORT_F(F32, q, 0x4d4); PORT_F(F32, p, 0x1dc) = n; if (!(n < PORT_F(F32, q, 0x4dc) * lbl_80364D34[0]) && !PORT_F(S32, p, 0x204)) { char* g = PORT_F(GP(char), p, 0); PORT_F(GP(char), p, 0x204) = ParticleEmitter_Create(lbl_80364B74, g + 0x34, g + 0x64, 0, 0, 0, 0, 0, -1); } } if (PORT_F(F32, p, 0x1dc) > PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x604)) PORT_F(F32, p, 0x1dc) = PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x604); }
