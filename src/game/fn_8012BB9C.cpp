#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Machine {
    char p0[0x128];
    struct Tuning { char p0[0x40]; F32 riseSpeed; };
    GP(Tuning) tuning;
    char p12c[0x5cc - 0x12c];
    F32 grace;
    char p5d0[0x280c - 0x5d0];
    S32 doubled;
    char p2810[0x2818 - 0x2810];
    S32 f2818;
    char p281c[0x2824 - 0x281c];
    S32 enabled;
    int Enabled() const { return enabled; }
};
struct Meter {
    char p0[0x1b0];
    S32 mode;
};
struct AnimState { char p0[0xa]; S16 id; };
struct Anim { char p0[0xf0]; GP(AnimState) cur; };
struct Probe { char pad[4]; VS1(a) virtual void Height(F32* out); };
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
    char p70[0x80 - 0x70];
    GP(Anim) anim;
    char p84[0x1dc - 0x84];
    S32 flags;
    char p1e0[0x210 - 0x1e0];
    S32 f210;
    char p214[0x2e0 - 0x214];
    F32 cost;
    char p2e4[0x3c4 - 0x2e4];
    GP(Probe) ground;
    char p3c8[0x5bf8 - 0x3c8];
    GP(Meter) meter;
};
struct Comp {
    GP(Player) pl;
    char p4[0xf0 - 4];
    GP(Machine) sm;
    char pf4[0x2e4 - 0xf4];
    F32 f2e4;
    F32 leftGround;
    F32 f2ec;
    S32 f2f0;
    Vec3f goal;
    char p300[0x318 - 0x300];
    S32 jumping;
    S32 canDouble;
    S32 second;
    S32 boosted;
};
extern "C" {
extern F32 lbl_803D527C[];               // game time
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
int fn_8011A730(Meter*);                 // sprint requested
float fn_80182684(Meter*, int);          // power left
}
static inline bool Has(Meter* m, float cost) { return fn_80182684(m, 0x14) >= cost; }
static inline bool Late(float span, float now, float since) { return now > since + span; }
// Player jump button handling (alt = the alternative jump animation 0x3500). First jump: within the grace time
// after leaving the ground (s+0x2e8 + state machine +0x5cc), boosted (s+0x324) when sprinting with power to spare.
// Double jump (s+0x31c): while rising faster than the state's threshold in the jump animation. Also jumps out of two
// player flag conditions (pl+0x1dc bit 2 when 0.5 above the ground object's height, bit 4 unless power mode 1).
extern "C" void fn_8012BB9C(Comp* s, int alt)
{
    if (s->pl->f210 > 2)
        return;
    if (!s->jumping && !s->canDouble && !Late(s->sm->grace, lbl_803D527C[0], s->leftGround)
        && (s->pl->anim->cur->id != 0x300 || !s->sm->enabled)) {
        if (alt)
            CAvatar_StartAnimation(s->pl, 0x3500, s->sm->enabled ^ 1, 0, 0, 1);
        else
            CAvatar_StartAnimation(s->pl, 0x300, s->sm->enabled ^ 1, 0, 0, 1);
        s->f2f0 = -1;
        s->f2ec = 0.0f;
        s->f2e4 = 0.0f;
        s->jumping = 1;
        s->second = 0;
        s->sm->doubled = 0;
        s->sm->f2818 = 0;
        if (fn_8011A730(s->pl->meter) && Has(s->pl->meter, s->pl->cost))
            s->boosted = 1;
        else
            s->boosted = 0;
    } else if (s->canDouble && !s->sm->Enabled() && s->pl->anim->cur->id == 0x300 && !s->boosted && !s->second) {
        if (s->pl->vel.y <= s->sm->tuning->riseSpeed)
            return;
        if (alt)
            CAvatar_StartAnimation(s->pl, 0x3500, 1, 0, 0, 1);
        else
            CAvatar_StartAnimation(s->pl, 0x300, 1, 0, 0, 1);
        s->f2f0 = -1;
        s->f2ec = 0.0f;
        s->f2e4 = 0.0f;
        s->boosted = 0;
        s->jumping = 1;
        s->second = 1;
        s->sm->doubled = 1;
    } else if (!s->sm->enabled && !s->second && (s->pl->flags & 2)) {
        F32 unused[16];                  // only reserves its stack space
        PORT_TEMP0(F32, h);
        s->pl->ground->Height(&h);
        if (s->pl->pos.y - h <= 0.5f)
            return;
        CAvatar_StartAnimation(s->pl, 0x300, s->sm->enabled ^ 1, 0, 0, 1);
        s->f2f0 = -1;
        s->f2ec = 0.0f;
        s->f2e4 = 0.0f;
        s->boosted = 0;
        s->jumping = 1;
        s->second = 1;
        s->sm->doubled = 1;
    } else if ((s->pl->flags & 4) && !s->sm->enabled && s->pl->meter->mode != 1) {
        CAvatar_StartAnimation(s->pl, 0x300, 1, 0, 0, 1);
        s->f2f0 = -1;
        s->f2ec = 0.0f;
        s->f2e4 = 0.0f;
        s->boosted = 0;
        s->jumping = 1;
        s->second = 1;
        s->sm->doubled = 1;
        s->pl->flags &= ~4;
    }
}
