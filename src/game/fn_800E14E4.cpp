#include "port/types.h"
extern "C" int Sound__Play3DWithSourceAndVolumePitch(char*, char*, float, float, int);
extern "C" char* strcpy(char*, const char*);
extern "C" int strcat(char*, const char*);
extern "C" int AvatarVoice__Say(char*, char*, int, float);
extern "C" int ParticleEffect_Spawn(char*, char*, int, int, int, float, float, int, float, float, int, int, int, int);
extern "C" void fn_800E14E4(char* p, char* name) { if (!name) return; float k = 1.0f; char* pos = p + 0x34; Sound__Play3DWithSourceAndVolumePitch(name, pos, k, 0.0f, 0); char buf[100]; strcpy(buf, name); strcat(buf, "2"); AvatarVoice__Say(p + 0x9ac, buf, 0, k); ParticleEffect_Spawn(name, pos, 0, 0, 0, 0.0f, k, 0, k, k, 0, -1, 0, 0); }
