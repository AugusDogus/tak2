// ppcdiff-run: --sane PPC_RET=fn_80119BE8=1 PPC_POKE=a1+0x954=1
// ppcdiff-run: --sane PPC_RET=fn_80119BE8=0 PPC_POKE=a1+0x954=0
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=2000.0 PPC_POKE=a1+0x954=1
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=-2000.0 PPC_POKE=a1+0x954=1
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=10.0 PPC_POKE=a1+0x954=1
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=-10.0 PPC_POKE=a1+0x954=0
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=1.0 PPC_POKE=a1+0x954=1 PPC_AFTER=fn_80119D18:a2+0=0
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=1.0 PPC_POKE=a1+0x954=1 PPC_AFTER=fn_80119D18:a2+0=0x3f800000
#include "port/types.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees -> radians
int fn_80119BE8(char*, int);             // button held
void fn_80119D18(char*, F32*, F32*);     // out a2=1 a3=1   triggers
void fn_80119D54(char*, F32*, F32*);     // out a2=1 a3=1   second stick
float fn_80119DF0(float, float);         // stick angle
float fn_80119E68(float, float);         // stick magnitude
}
struct Player {
    char pad0[0x330];
    GP(char) pad;                        // +0x330 controller
};
struct Ride {
    GP(Player) player;
    char pad4[0x954 - 4];
    S32 grounded;                        // +0x954
    char pad958[0x99c - 0x958];
    F32 steer, leanIn;                   // +0x99c
    char pad9a4[0x9d8 - 0x9a4];
    F32 trigL, trigR, roll;              // +0x9d8
    char pad9e4[0xa54 - 0x9e4];
    F32 maxLean, lean;                   // +0xa54
};
// An angle outside +-1000 counts as 0, the rest is wrapped into [-pi, pi].
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (!(a >= -lbl_80406F68)) a += lbl_80406F6C;
    while (!(a <= lbl_80406F68)) a -= lbl_80406F6C;
    return a;
}
extern "C" void fn_801772D8(Ride* s, float sx, float sy)
{
    fn_80119E68(sx, sy);
    float ang = fn_80119DF0(sx, sy);
    fn_80119D18(s->player->pad, &s->trigL, &s->trigR);
    s->roll = 0.0f;
    if (fn_80119BE8(s->player->pad, 0x11)) s->roll -= 1.0f;
    if (fn_80119BE8(s->player->pad, 0x12)) s->roll += 1.0f;
    PORT_TEMP0(F32, rx);
    PORT_TEMP0(F32, ry);
    fn_80119D54(s->player->pad, &rx, &ry);
    s->roll += rx;
    s->steer = -WrapPi(ang);
    if (s->grounded) s->leanIn = -sx * s->maxLean;
    else s->leanIn = 0.0f;
    s->lean = s->trigL;
    if (s->lean == 0.0f || !s->grounded) s->maxLean = lbl_80406F88 * 60.0f;
}
