#include "port/types.h"
#include "math/vec.h"
struct Player { char pad0[0x34]; Vec3f pos; };
struct Ride {
    GP(Player) player;
    char pad4[0xce0 - 4];
    F32 soundTimer;                      // +0xce0
    Vec3f soundPos, soundDir;            // +0xce4
};
extern "C" {
extern S32 lbl_80405F88;                 // random seed
int Sound__Play3DWithVolumePitch(const char*, Vec3f*, Vec3f*, int, float, float);   // in a2=3 a3=3   positioned sound with a direction
float RandRange(S32* seed, float lo, float hi);
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
// Ambient fly-by sound of the ride (s; *s = player): a timer (+0xce0) counts down by dt; when it runs out it is
// re-armed to 60..120, a point within +-30 around (0..30 above) the player is picked (+0xce4) together with a random
// unit direction (+0xcf0), and the sound is started there.
extern "C" void fn_8016F6CC(Ride* s, float dt)
{
    s->soundTimer -= dt;
    if (s->soundTimer > 0.0f) return;
    s->soundTimer = RandRange(&lbl_80405F88, 60.0f, 120.0f);
    float x = X(s->player->pos) + RandRange(&lbl_80405F88, -30.0f, 30.0f);
    float y = Y(s->player->pos) + RandRange(&lbl_80405F88, 0.0f, 30.0f);
    float z = Z(s->player->pos) + RandRange(&lbl_80405F88, -30.0f, 30.0f);
    s->soundPos.Set(x, y, z);
    s->soundDir.Set(RandRange(&lbl_80405F88, -1.0f, 1.0f),
                    RandRange(&lbl_80405F88, -1.0f, 1.0f),
                    RandRange(&lbl_80405F88, -1.0f, 1.0f));
    s->soundDir.Normalize();
    Sound__Play3DWithVolumePitch("Hawk_screech", &s->soundPos, &s->soundDir, 0, 1.0f, 0.0f);
}
