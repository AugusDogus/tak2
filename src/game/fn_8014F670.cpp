// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_VZERO=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_VZERO=1 PPC_POKE=a1+0x560=1
// ppcdiff-run: --sane PPC_VZERO=1 PPC_POKE=a1+0x560=2,a1+0x5c4=0xffffffff
// ppcdiff-run: --sane PPC_VZERO=1 PPC_POKE=a1+0x560=3
// ppcdiff-run: --sane PPC_POKE=a1+0x560=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x560=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x560=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" GP(char) lbl_80405948;
extern "C" float fn_802DD1A8(char*, int);
struct Probe { char pad[4]; VS1(a) virtual void Get(void* out); };
struct Player { char p0[0x5c]; F32 f5c; char p60[8]; F32 vy; char p6c[0x2e0]; Vec3f pos; char p358[0x74]; GP(Probe) inWater; GP(Probe) surface; GP(Probe) material; };
struct Config { F32 f0, f4, f8, fc, f10; };
struct Swim {
    GP(Player) pl; GP(char) vt; GP(Config) cfg; char pc[0x554]; S32 state; char p564[0x48]; F32 surf; S32 under; char p5b4[0xc];
    F32 f5c0; S32 material; F32 f5c8; char p5cc[0x18]; Vec3f pos; F32 depth;
};
static inline float Max(float a, float b) { if (a > b) return a; return b; }
// Water tracking of the swim state (s; owner at +0, config at +8): the surface height +0x5ac comes from the
// owner's water probe (+0x3d0) when the in-water probe (+0x3cc) reports water, else it is the owner's height
// (+0x350) plus the larger of config +0x10 + 0.01 and +0x5f0. With depth = surface - height: state 1 turns into 3
// when deeper than config +0x10 or moving up (+0x68); +0x5b0 is set in state 2, or in state 3 with less than config
// +0xc of depth. The owner's position is kept in +0x5e4 (its y lowered to surface - +0x5f0 when shallower), the
// surface material comes from probe +0x3d4 (+0x5c4, with its value +0x5c8), and +0x5c0 is cleared.
extern "C" void fn_8014F670(Swim* s)
{
    PORT_TEMP0(S32, inWater);
    s->pl->inWater->Get(&inWater);
    if (inWater)
        s->pl->surface->Get(&s->surf);
    else
    { float y = s->pl->pos.y; s->surf = y + Max(s->depth, s->cfg->f10 + 0.01f); }
    float depth = s->surf - s->pl->pos.y;
    if (s->state == 1 && (depth > s->cfg->f10 || s->pl->vy > 0.0f)) s->state = 3;
    s->under = s->state == 2 || (s->state == 3 && depth < s->cfg->fc);
    Vec3f& p = s->pos;
    p = s->pl->pos;
    if (depth < s->depth) p.y = s->surf - s->depth;
    s->pl->material->Get(&s->material);
    if (s->material != -1) s->f5c8 = fn_802DD1A8(lbl_80405948, s->material);
    s->f5c0 = 0.0f;
}
