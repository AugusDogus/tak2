#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS3(b) virtual void F(int); };

extern "C" char lbl_8035BE70[]; extern "C" char lbl_80361658[];
extern "C" void fn_8010F108(char*, int);
extern "C" int ParticleEffect_Spawn(char*, char*, int, int, int, float, float, int, float, float, int, int, int, int);
extern "C" int Sfx_Play2D(char*, float, GP(char)*, float);
extern "C" int Sound__SetHandleVolumeAndPitch(char*, float, float);
extern "C" int VoiceHandle__Destroy(char*, int);
extern "C" void fn_80118C20(char*);
extern "C" void fn_8016C19C(char* p) { char* g = PORT_F(GP(char), p, 0); if (PORT_F(S32, g, 0x636c) > 0) { ((V*)g)->F(1); float k = 1.0f; PORT_F(F32, PORT_F(GP(char), p, 0), 0x6370) = k; fn_8010F108(PORT_F(GP(char), p, 0), 0); ParticleEffect_Spawn(lbl_8035BE70, PORT_F(GP(char), p, 0) + 0x34, 0, 0, 0, 0.0f, k, 0, k, k, 0, -1, 0, 0); GP(char) h; Sfx_Play2D(lbl_80361658, k, &h, 0.0f); Sound__SetHandleVolumeAndPitch(h, k, k); if (h) VoiceHandle__Destroy(h, 3); fn_80118C20(PORT_F(GP(char), p, 0)); } PORT_F(S32, PORT_F(GP(char), p, 0), 0x636c)++; }
