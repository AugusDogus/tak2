// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=7
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=8,0x920001a0=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=8,0x920001a0=0,0x92000150=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=8,0x920001a0=0,0x92000150=1 PPC_RET=fn_8010F1DC=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=8,0x920001a0=0,0x92000150=1 PPC_RET=fn_8010F1DC=1 PPC_RETF=fn_80182684=399.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=8,0x920001a0=0,0x92000150=0 PPC_RET=fn_8010F1DC=1 PPC_RETF=fn_80182684=400.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=9,0x920001a0=0,0x92000150=1 PPC_RET=fn_8010F1DC=1 PPC_RETF=fn_80182684=1000.0
#include "port/types.h"
#include "math/vec.h"
struct Meter;
struct Player {
    char p0[0x5bf8];
    GP(Meter) meter;
    char p5bfc[0x6524 - 0x5bfc];
    S32 charges;
};
struct Body {
    char p0[0x64];
    Vec3f vel;
};
struct Flea {
    GP(Player) own;
    char p4[0x150 - 4];
    S32 state;
    GP(Body) body;
    char p158[0x1a0 - 0x158];
    GP(char) effect;
    U8 node;
    char p1a5[3];
    Vec3f anchor;
};
extern "C" {
int fn_8010F1DC(Player*);
int fn_8011B0F8(Meter*, int, float);     // spend meter energy
float fn_80182684(Meter*, int);          // meter energy
int fn_801C0BD0(const char*, Body*, float, float, int);   // sound on an object
Vec3f fn_8023BF5C(Body*, int);           // node position
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);   // spawn effect
char* fn_80293088(const char*, Vec3f*, Vec3f*, int, int, int, int, int, int);   // attached effect
}
// Charge effect of a player ability (s; owner at +0), available from 8 charges on: while the attached effect
// (+0x1a0) exists its anchor position (+0x1a8) follows node +0x1a4 of the model +0x154. A new one starts in
// stages 0 / 1 (+0x150) when the owner allows it and the meter holds 400: the energy is spent, a burst effect is
// spawned at the node, the attached effect is created (moving with the model's velocity, +0x64) and a sound plays.
extern "C" void fn_80164D54(Flea* s)
{
    if (s->own->charges < 8) return;
    if (s->effect) s->anchor = fn_8023BF5C(s->body, s->node);
    if (s->state > 1 || s->effect) return;
    if (!fn_8010F1DC(s->own)) return;
    float cost = 400.0f;
    if (fn_80182684(s->own->meter, 0x14) < cost) return;
    fn_8011B0F8(s->own->meter, 0, cost);
    s->anchor = fn_8023BF5C(s->body, s->node);
    fn_8028D774("JujuFleaIgnite", &s->anchor, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    s->effect = fn_80293088("JujuFleaTrail", &s->anchor, &s->body->vel, 0, 0, 0, 0, 0, -1);
    fn_801C0BD0("thwark_xpld", s->body, 0.5f, 20.0f, 0);
}
