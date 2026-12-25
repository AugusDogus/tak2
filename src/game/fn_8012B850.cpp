// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92100000,0x92102824=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92100000,0x92102824=1,0x92102850=0,a1+0=0x92200000,0x92205bf8=0x92300000,0x923001b0=1
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92100000,0x92102824=1,0x92102850=0,a1+0x31c=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92100000,0x92102824=1,0x92102850=1
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92100000,0x92102824=0 PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_803D527C[];           // game time
struct Machine {
    char p0[0x2824];
    S32 enabled;
    char p2828[0x2850 - 0x2828];
    S32 active;
    bool Busy() const { return enabled && active; }
};
struct Meter {
    char p0[0x1b0];
    S32 mode;
};
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
    char p70[0x5bf8 - 0x70];
    GP(Meter) meter;
};
struct Comp {
    GP(Player) pl;
    char p4[0xf0 - 4];
    GP(Machine) sm;
    char pf4[0x2ec - 0xf4];
    F32 started;
    S32 f2f0;
    Vec3f goal;
    char p300[0x31c - 0x300];
    S32 stamp;
};
extern "C" void fn_8012BB9C(Comp* s, int alt);
static inline Vec3f& Self(Vec3f& v) { return v; }
// Launch the player (*s) towards the point s+0x2f4 (not while the component's charge +0xf0 is both enabled and
// active): unless the power meter is in mode 1 the launch effect is started (time stamp +0x2ec when +0x31c); the
// unit direction to the point, raised by 0.6, times 7 is added to the player's velocity (+0x64).
extern "C" void fn_8012B850(Comp* s)
{
    if (s->sm->Busy())
        return;
    if (s->pl->meter->mode != 1) {
        if (s->stamp)
            s->started = lbl_803D527C[0];
        fn_8012BB9C(s, 0);
    }
    Vec3f d = s->goal - s->pl->pos;
    d.Normalize();
    Self(d).y += 0.6f;
    d = d * 7.0f;
    s->pl->vel += d;
}
