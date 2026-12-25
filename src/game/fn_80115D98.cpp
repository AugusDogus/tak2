#include "port/types.h"
extern "C" F32 lbl_8035FAF4[];
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" float ts_PopFloat(char*, int);
extern "C" int ts_PopInt(char*, int);
extern "C" void SfxLoop_Stop(char*);
extern "C" int Sfx_Play3D(char*, char*, float, float, char*);
extern "C" int VoiceHandle__Destroy(char*, int);
extern "C" void TempAvatarPlaySfx(char* p, int i) { S32 own = 1; char* h = ts_PopString(PORT_F(GP(char), p, 0x80), i, &own); float t = ts_PopFloat(PORT_F(GP(char), p, 0x80), i); int k = ts_PopInt(PORT_F(GP(char), p, 0x80), i); SfxLoop_Stop(p + 0x6368); if (Sfx_Play3D(h, p, t, lbl_8035FAF4[0], p + 0x6368) && !k) { if (PORT_F(GP(char), p, 0x6368)) VoiceHandle__Destroy(PORT_F(GP(char), p, 0x6368), 3); PORT_F(S32, p, 0x6368) = k; } own = 0; }
