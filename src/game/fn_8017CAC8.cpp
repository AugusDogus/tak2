#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=1,a1+0x190=1,a1+0x164=0 PPC_RET=fn_802ABEEC=0x6a01
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=1,a1+0x190=1,a1+0x164=0 PPC_RET=fn_802ABEEC=0x6a00
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=1,a1+0x190=0,a1+0x164=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=0,a1+0x164=1,a1+0x168=0x3f800000 PPC_ARGS=f1=0.016
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=0,a1+0x164=1,a1+0x168=0x3c000000 PPC_ARGS=f1=0.016
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=0,a1+0x164=1,a1+0x168=0xbf800000 PPC_ARGS=f1=0.016
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=0,a1+0x164=1,a1+0x168=0xbc000000 PPC_ARGS=f1=0.016
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=0,a1+0x164=1,a1+0x168=0 PPC_ARGS=f1=0.016
#include "math/vec.h"
struct State;
struct Launcher;
struct Ammo;
extern "C" {
int fn_800862D4(Ammo*, int);
int fn_80086358(Ammo*, int);
void fn_8011E288(Launcher*, int);
void fn_8011E528(Launcher*);
void fn_8017C720(State*);
void fn_8017CD7C(State*);
int fn_802ABEEC(char*, int);             // current animation id
}
struct Rot : Mtx33 {
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Ammo { char pad0[0x354]; };
struct Launcher {
    char pad0[0x50];
    Ammo ammo;                           // +0x50
    S32 count;                           // +0x3a4
    Vec3f dir;                           // +0x3a8
    F32 range;                           // +0x3b4
    char pad3b8[0xc];
    S32 busy;                            // +0x3c4
    void Load(int id, int n) { fn_80086358(&ammo, id); count = n; }
    void SetDir(Vec3f v) { dir = v; }
};
struct Player {
    char pad0[0x40];
    Rot rot;                             // +0x40
    char pad64[0x80 - 0x64];
    GP(char) model;                      // +0x80
    char pad84[0x5bfc - 0x84];
    Launcher launcher;                   // +0x5bfc
};
struct State {
    GP(Player) player;
    char pad4[0x160];
    S32 cooling;                         // +0x164
    F32 cooldown;                        // +0x168
    S32 armed;                           // +0x16c
    char pad170[0x1c];
    S32 item;                            // +0x18c
    S32 loaded;                          // +0x190
    S32 count;                           // +0x194
};
static inline void Approach(F32& v, float to, float d)
{
    if (!(v <= to)) {
        v -= d;
        if (!(v >= to)) v = to;
    } else if (!(v >= to)) {
        v += d;
        if (!(v <= to)) v = to;
    }
}
// Per-frame update of the ride-weapon state over dt: when armed and loaded and the player plays animation 0x6a01,
// the launcher gets the item and its count, range 5 and the player's forward axis as its direction, is reset and
// fired, and the state is disarmed. The cooldown moves towards 0 by dt and fn_8017C720 runs once it is there.
extern "C" void fn_8017CAC8(State* s, float dt)
{
    if (s->armed && s->loaded && (S16)fn_802ABEEC(s->player->model, 0) == 0x6a01) {
        fn_800862D4(&s->player->launcher.ammo, s->item);
        s->player->launcher.Load(s->item, s->count);
        s->player->launcher.range = 5.0f;
        s->player->launcher.SetDir(s->player->rot.Fwd());
        s->player->launcher.busy = 0;
        fn_8011E288(&s->player->launcher, 0);
        fn_8011E528(&s->player->launcher);
        fn_8017CD7C(s);
    }
    if (s->cooling) {
        Approach(s->cooldown, 0.0f, dt);
        if (!(__builtin_fabsf(s->cooldown) >= 1e-7f)) fn_8017C720(s);
    }
}
