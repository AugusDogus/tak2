#include "port/types.h"
#include "math/vec.h"
// ppcdiff-run: --sane PPC_POKE=a2+0x954=1
// ppcdiff-run: --sane PPC_POKE=a2+0x954=0 PPC_ARGS=a3=0
// ppcdiff-run: --sane PPC_POKE=a2+0x954=0 PPC_ARGS=a3=1
// ppcdiff-run: --sane PPC_POKE=a2+0x954=1 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_POKE=a2+0x954=0 PPC_ARGS=a3=0 PPC_FEWVALS=2
struct Player { char pad[0x40]; Mtx33 rot; };
struct Ride {
    GP(Player) player;
    char pad4[0x954 - 4];
    S32 airborne;       // +0x954
    char pad958[0x9e0 - 0x958];
    F32 boost;          // +0x9e0
    char pad9e4[0xa38 - 0x9e4];
    F32 boostScale;     // +0xa38
    char pada3c[0xbec - 0xa3c];
    Vec3f vel;          // +0xbec side, up, forward
    const Vec3f& Vel() const { return vel; }
};
extern "C" Vec3f fn_801711D0(Ride* s);
// World velocity of the ride from its local velocity (side, up, forward): while airborne the forward part runs
// along the track direction (fn_801711D0); otherwise along the player's forward axis, with the boost added unless
// `plain`. The up part is added to y as is.
extern "C" Vec3f fn_80171310(Ride* s, int plain)
{
    float up = s->Vel().y;
    float fwd = s->Vel().z;
    Vec3f v = s->vel;
    Vec3f& r = v;
    if (s->airborne) {
        r.y = 0.0f;
        r.z = 0.0f;
        v = v * s->player->rot;
        r.y += up;
        Vec3f d;
        d = fn_801711D0(s);
        v += d * fwd;
    } else {
        if (!plain) r.z += s->boost * s->boostScale;
        r.y = 0.0f;
        v = v * s->player->rot;
        r.y += up;
    }
    return v;
}
