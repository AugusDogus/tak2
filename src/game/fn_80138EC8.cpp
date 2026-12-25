// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92002824=0,0x92002818=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92002824=0,0x92002818=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=3,0x92002824=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=1,0x92002824=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=0,0x92002824=0,0x92002818=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100210=0,0x92002824=0,0x92002818=0
#include "port/types.h"
#include "math/vec.h"
struct Player {
    char p0[0x40]; Mtx33 rot; Vec3f vel; char p70[0x210 - 0x70]; S32 state;
    const Mtx33& Rot() const { return rot; }
};
struct Config { char p0[0x34]; F32 up, forward, hang; };
struct State {
    GP(Player) pl; char p4[0x128 - 4]; GP(Config) cfg; char p12c[0x2800 - 0x12c];
    F32 f2800; char p2804[0x2810 - 0x2804]; S32 swinging; F32 swingTime; S32 jumps; char p281c[0x2824 - 0x281c];
    S32 want; char p2828[0x2830 - 0x2828]; F32 f2830; char p2834[0x28c8 - 0x2834];
    S32 c8, cc; char p28d0[0x28e8 - 0x28d0]; F32 upSpeed; char p28ec[0x295c - 0x28ec]; F32 jumpTime;
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
extern "C" {
void fn_8011507C(Player*, int, int);     // store the step
void fn_8013C2A4(State*, int);
int fn_801C0BD0(const char*, Player*, float, float, int);   // sound on an object
}
// Jump start of the player state (s; owner at +0), refused (step 0) in owner states above 2 or on a surface
// (+0x2824): the jump time comes from +0x295c, the up speed from +0x28e8, the swing timer starts; for the first
// two jumps (+0x2818 <= 1) the config's (+0x128) hang time +0x3c is taken and its launch vector (0, +0x34, +0x38)
// is turned by the owner's matrix (+0x40): the vertical part replaces the up speed, the horizontal part is added
// to the velocity (+0x64). Then the state is reset, the pending pair set, step 1 stored and the jump sound played.
extern "C" void fn_80138EC8(State* s)
{
    if (s->pl->state <= 2 && !s->want) {
    s->f2800 = s->jumpTime;
    s->pl->vel.y = s->upSpeed;
    s->swinging = 1;
    if (s->jumps <= 1) {
        s->swingTime = s->cfg->hang;
        Vec3f v(0.0f, s->cfg->up, s->cfg->forward);
        Vec3f d = v * s->pl->rot;
        s->pl->vel.y = d.y;
        SetY(d, 0.0f);
        s->pl->vel += d;
    }
    fn_8013C2A4(s, 0);
    s->f2830 = 0.0f;
    s->c8 = 1;
    s->cc = 1;
    fn_8011507C(s->pl, 1, 0);
    fn_801C0BD0("Tak_glide", s->pl, 1.0f, 0.0f, 0);
    } else {
        fn_8011507C(s->pl, 0, 0);
    }
}
