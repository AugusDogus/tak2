#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" char lbl_80364158[];
extern "C" char lbl_80354C38[];
extern "C" int AvatarVoice__Say(char*, char*, int, float);
extern "C" char* ParticleEmitter_Create(char*, char*, int, int, int, int, int, int, int);
extern "C" void fn_80153A68(char* p) { if (PORT_F(F32, p, 0x18) > 0.0f) { PORT_F(F32, p, 0x18) -= lbl_803D5278[0]; if (!(PORT_F(F32, p, 0x18) > 0.0f)) AvatarVoice__Say(PORT_F(GP(char), p, 0) + 0x6394, lbl_80364158, 1, 1.0f); } if (PORT_F(F32, p, 0x44) > 0.0f && PORT_F(S32, p, 8) < 0) { PORT_F(F32, p, 0x44) -= lbl_803D5278[0]; if (!(PORT_F(F32, p, 0x44) > 0.0f)) PORT_F(GP(char), p, 0x40) = ParticleEmitter_Create(lbl_80354C38, p + 0x48, 0, 0, 0, 0, 0, 0, -1); } }
