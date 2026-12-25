#include "port/types.h"
extern "C" int Sfx_Play3D(const char*, char*, float, float, int);
extern "C" int ParticleEffect_Spawn(const char*, char*, int, int, int, float, float, int, float, float, int, int, int, int);
extern "C" void fn_801784C4(char*); extern "C" void fn_802D3300(char*, int, int, int, int); extern "C" void CMenuItem_Draw(char*);
extern "C" void fn_80177154(char* p) {
    PORT_F(F32, p, 0xa18) = 0.0f;
    if (!(PORT_F(F32, p, 0xa28) >= 0.0f)) PORT_F(F32, p, 0xa28) = 0.0f;
    if (PORT_F(S32, p, 0x964))
        Sfx_Play3D("wipeout_rocks", PORT_F(GP(char), p, 0), 1.0f, 0.0f, 0);
    else {
        Sfx_Play3D("wipeout_snow", PORT_F(GP(char), p, 0), 1.0f, 0.0f, 0);
        ParticleEffect_Spawn("SB_Snow_Burst", PORT_F(GP(char), p, 0) + 0x34, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    fn_801784C4(p + 0xa5c);
    char* t = p + 0x748;
    PORT_F(F32, p, 0xa00) = 0.0f;
    fn_802D3300(t, 0xff, 0x20, 0x20, 0xff);
    CMenuItem_Draw(t);
    PORT_F(F32, p, 0x938) = 0.0f;
}
