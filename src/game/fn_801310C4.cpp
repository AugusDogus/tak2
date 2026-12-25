#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
void fn_8010F108(char*, int);
void fn_80115A54(char*, float);          // set the shown health
int CAvatar_StartAnimation(char*, int, int, int, int, int);   // start a move
void fn_80118C20(char* p);
int fn_8013D230(void*);
int Sfx_Play2D(const char*, float, GP(void)*, float);   // out a2=1   play a sound, returning its handle
int Sound__SetHandleVolumeAndPitch(void* h, float f1, float f2);
int VoiceHandle__Destroy(void* p, int v);
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);   // spawn effect
}
struct Actor { char pad[0x30]; VS8(a) VS3(b) virtual void Show(S32 on); };
// Respawn of the player (owner of s): move 0x100 and +0x364 set; from the second time on (+0x636c counts) the
// owner is shown again with +0x6370 = 1, a puff is spawned, the respawn jingle plays (a different one in mode
// 0xf, where the shown health is also refreshed from +0x220) at full volume in channel group 3, and the owner's
// trail is restarted.
extern "C" void fn_801310C4(char* s)
{
    CAvatar_StartAnimation(F(GP(char), s, 0), 0x100, 1, 1, 0, 1);
    F(S32, F(GP(char), s, 0), 0x364) = 1;
    char* own = F(GP(char), s, 0);
    if (F(S32, own, 0x636c) > 0) {
        ((Actor*)own)->Show(1);
        F(F32, F(GP(char), s, 0), 0x6370) = 1.0f;
        fn_8010F108(F(GP(char), s, 0), 0);
        ParticleEffect_Spawn("TakAppear", (Vec3f*)(F(GP(char), s, 0) + 0x34), 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        PORT_TEMP0(GP(void), h);
        if (fn_8013D230(s) == 0xf) {
            Sfx_Play2D("guardian_respawn", 1.0f, &h, 0.0f);
            fn_80115A54(F(GP(char), s, 0), F(F32, F(GP(char), s, 0), 0x220));
        } else {
            Sfx_Play2D("tak_respawn", 1.0f, &h, 0.0f);
        }
        Sound__SetHandleVolumeAndPitch(h, 1.0f, 1.0f);
        if (h != 0) VoiceHandle__Destroy(h, 3);
        fn_80118C20(F(GP(char), s, 0));
    }
    own = F(GP(char), s, 0);
    F(S32, own, 0x636c) = F(S32, own, 0x636c) + 1;
}
