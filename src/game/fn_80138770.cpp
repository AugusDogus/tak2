// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0,0x924001b8=0xc PPC_RET=fn_802AFFB4=8
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0,0x924001b8=0xc,0x92106188=0,0x9210618c=0
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0,0x924001b8=3
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0x92500000 PPC_RET=fn_80083270=1
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0x92500000 PPC_RET=fn_80083270=0
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0,0x9230000a=0x3000000
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x9200002c=0,0x9230000a=0x2000000
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x92100210=3
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e4=0x77
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e4=0x77,0x92100210=5
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038ec=0x77,0x924001b8=0
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038ec=0x77,0x924001b8=1
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038ec=0x77,0x92100210=5
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x55,a1+0x2970=0,0x920038e0=0x55
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x55,a1+0x2970=0,0x920038e4=0x55
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=0,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=0,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e0=0x77,0x92106188=0,0x9210618c=0
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=0,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0,0x920038e4=0x77
// ppcdiff-run: PPC_POKE=0x803D5298=1,0x80404F64=0x92000000,a1+0=0x92100000,0x92100210=0,0x92100080=0x92200000,0x922000f0=0x92300000,0x92105bf8=0x92400000,a1+0x2824=1,a1+0x282c=0x77,a1+0x296c=0x77,a1+0x2970=0x42c80000,0x920038e0=0x77
#include "port/types.h"
#include "math/vec.h"
struct Player;
struct Clock { char p0[0x1c]; F32 dt; char p20[0x1c]; S32 running; };
struct Skin { char p0[0xa]; S16 kind; };
struct Model { char p0[0xf0]; GP(Skin) skin; char pf4[0x108 - 0xf4]; char anim[1]; };
struct Motion { char p0[0x1b8]; S32 state; int Busy() { int r = 1; if (state == 0) r = 0; return r; } };
struct Player {
    char p0[0x34]; Vec3f pos; char p40[0x80 - 0x40]; GP(Model) model; char p84[0x210 - 0x84]; S32 life;
    char p214[0x5bf8 - 0x214]; GP(Motion) motion; char p5bfc[0x6188 - 0x5bfc]; GP(char) burnA; GP(char) burnB;
};
struct Globals { char p0[0x2c]; GP(char) level; char p30[0x38e0 - 0x30]; S32 fire, tar, f38e8, thorn; };
struct Comp {
    GP(Player) player; char p4[0x2824 - 4]; S32 onSurface; S32 f2828; S32 surface; char p2830[0x296c - 0x2830]; S32 cur; F32 timer;
    void Tick(float dt) { timer -= dt; }
};
extern "C" {
extern Clock lbl_803D525C;
extern Globals* lbl_80404F64;
int fn_80083270(char* o, Vec3f* p);
void fn_80115880(Player*, float);          // change the player's health by an amount
int fn_80115E5C(Player*, const char*, float);    // play an animation on the player
void fn_801187FC(Player*, int, int, int, int, int);   // hit reaction
void fn_80138A7C(Comp*);
void fn_80138B2C(Comp*);
void fn_8028741C(char*, int);            // effect on/off
int fn_802AFFB4(char*);
}
// Hazard-surface tick of a player component (s; *s = player). While the player stands on a surface (s+0x2824) its
// surface id (s+0x282c) is tracked in s+0x296c with a countdown s+0x2970 (restarted from 0 on a change). When the
// countdown is not above 0 the surface kind decides: globals+0x38e0 burns (hit reaction or, in state 0xc, a slow
// burn; both effects on), +0x38e4 drains health and calls fn_80138A7C, +0x38ec hurts when the player's state is 0;
// any other surface parks the countdown at a huge value. On leaving a surface the burn effects are switched off, or
// fn_80138B2C for the drain surface.
extern "C" void fn_80138770(Comp* s)
{
    if (!lbl_803D525C.running) return;
    int prev = s->cur;
    if (s->onSurface) {
        if (s->surface != prev) {
            s->cur = s->surface;
            s->timer = 0.0f;
        }
        s->Tick(lbl_803D525C.dt);
        if (!(s->timer > 0.0f)) {
            if (s->cur == lbl_80404F64->fire) {
                if (s->player->life <= 2) {
                    if (lbl_80404F64->level) {
                        PORT_TEMP(Vec3f, p)(s->player->pos);
                        if (fn_80083270(lbl_80404F64->level, &p) == 1) goto out;
                    }
                    if (s->player->model->skin->kind != 0x300 && s->player->model->skin->kind != 0x200) {
                        float div;
                        if (s->player->motion->state == 0xc) {
                            div = 20.0f;
                            if (fn_802AFFB4(s->player->model->anim) == 8) fn_80115E5C(s->player, "hit_grunt", 1.0f);
                        } else {
                            fn_801187FC(s->player, 0x2300, 0, 1, 0, 1);
                            div = 1.0f;
                        }
                        fn_80115880(s->player, -1.0f / div * lbl_803D525C.dt);
                        if (s->player->burnA) fn_8028741C(s->player->burnA, 1);
                        if (s->player->burnB) fn_8028741C(s->player->burnB, 1);
                    }
                }
            } else if (s->cur == lbl_80404F64->tar) {
                if (s->player->life <= 2) {
                    fn_80115880(s->player, lbl_803D525C.dt * -10.0f);
                    fn_80138A7C(s);
                    fn_80115E5C(s->player, "hit_grunt", 1.0f);
                }
            } else if (s->cur == lbl_80404F64->thorn) {
                if (s->player->life <= 2 && !s->player->motion->Busy()) {
                    fn_801187FC(s->player, 0x2300, 0, 1, 0, 1);
                    fn_80115880(s->player, lbl_803D525C.dt * -0.33333334f);
                }
            } else s->timer = 3.39e38f;
        }
    } else s->cur = -1;
out:
    if (s->cur != prev) {
        if (prev == lbl_80404F64->fire) {
            if (s->player->burnA) fn_8028741C(s->player->burnA, 0);
            if (s->player->burnB) fn_8028741C(s->player->burnB, 0);
        } else if (prev == lbl_80404F64->tar) fn_80138B2C(s);
    }
}
