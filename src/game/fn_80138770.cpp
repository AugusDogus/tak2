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
extern Clock gTime;
extern Globals* gWorld;
int fn_80083270(char* o, Vec3f* p);
void fn_80115880(Player*, float);          // change the player's health by an amount
int fn_80115E5C(Player*, const char*, float);    // play an animation on the player
int CAvatar_StartAnimation(Player*, int, int, int, int, int);   // hit reaction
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
    if (!gTime.running) return;
    int prev = s->cur;
    if (s->onSurface) {
        if (s->surface != prev) {
            s->cur = s->surface;
            s->timer = 0.0f;
        }
        s->Tick(gTime.dt);
        if (!(s->timer > 0.0f)) {
            if (s->cur == gWorld->fire) {
                if (s->player->life <= 2) {
                    if (gWorld->level) {
                        PORT_TEMP(Vec3f, p)(s->player->pos);
                        if (fn_80083270(gWorld->level, &p) == 1) goto out;
                    }
                    if (s->player->model->skin->kind != 0x300 && s->player->model->skin->kind != 0x200) {
                        float div;
                        if (s->player->motion->state == 0xc) {
                            div = 20.0f;
                            if (fn_802AFFB4(s->player->model->anim) == 8) fn_80115E5C(s->player, "hit_grunt", 1.0f);
                        } else {
                            CAvatar_StartAnimation(s->player, 0x2300, 0, 1, 0, 1);
                            div = 1.0f;
                        }
                        fn_80115880(s->player, -1.0f / div * gTime.dt);
                        if (s->player->burnA) fn_8028741C(s->player->burnA, 1);
                        if (s->player->burnB) fn_8028741C(s->player->burnB, 1);
                    }
                }
            } else if (s->cur == gWorld->tar) {
                if (s->player->life <= 2) {
                    fn_80115880(s->player, gTime.dt * -10.0f);
                    fn_80138A7C(s);
                    fn_80115E5C(s->player, "hit_grunt", 1.0f);
                }
            } else if (s->cur == gWorld->thorn) {
                if (s->player->life <= 2 && !s->player->motion->Busy()) {
                    CAvatar_StartAnimation(s->player, 0x2300, 0, 1, 0, 1);
                    fn_80115880(s->player, gTime.dt * -0.33333334f);
                }
            } else s->timer = 3.39e38f;
        }
    } else s->cur = -1;
out:
    if (s->cur != prev) {
        if (prev == gWorld->fire) {
            if (s->player->burnA) fn_8028741C(s->player->burnA, 0);
            if (s->player->burnB) fn_8028741C(s->player->burnB, 0);
        } else if (prev == gWorld->tar) fn_80138B2C(s);
    }
}
