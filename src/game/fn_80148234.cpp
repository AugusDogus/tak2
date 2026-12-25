// ppcdiff-run: PPC_RET=fn_801150AC=30
// ppcdiff-run: PPC_RET=fn_801150AC=0
// ppcdiff-run: PPC_RET=fn_801150AC=45 PPC_POKE=a1+0=0x92100000,0x921064b8=0x3f800000,0x9210036c=0x40a00000
// ppcdiff-run: PPC_RET=fn_801150AC=45 PPC_POKE=a1+0=0x92100000,0x921064b8=0x40a00000,0x9210036c=0xbf800000
// ppcdiff-run: PPC_RET=fn_801150AC=45 PPC_POKE=a1+0=0x92100000,0x921064b8=0x459c4000,0x9210036c=0
// ppcdiff-run: PPC_RET=fn_801150AC=45 PPC_POKE=a1+0=0x92100000,0x921064b8=0xc59c4000,0x9210036c=0
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68, lbl_80406F6C;   // pi, 2 pi
int fn_801150AC(char*, int);             // script argument as an int
float fn_801150D0(char*, int);           // script argument as a float
float fn_8018D25C(float);                // cosf
float fn_8018D424(float);                // sinf
}
struct M33 : Mtx33 {
    void SetRotY(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
};
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x36c - 0x40];
    F32 yaw;
    char p370[0x64b8 - 0x370];
    F32 toYaw;      // heading of the target
    Vec3f target;
    Vec3f goal;
};
struct Move { GP(Player) o; char p4[0xfc]; Vec3f vel; F32 turn, end, last; };
// Scripted "move to a spot beside the target" start of a player component: the script arguments are a side offset,
// an unused value, a forward offset and a duration in frames. The goal is the target point minus the offset turned
// by the target heading, at the player's own height; vel gets there in the duration (y = 0) and turn is the rate
// towards the target heading.
extern "C" void fn_80148234(Move* s, int arg)
{
    float side = fn_801150D0((char*)(Player*)s->o, arg);
    fn_801150D0((char*)(Player*)s->o, arg);
    float fwd = fn_801150D0((char*)(Player*)s->o, arg);
    s->end = (float)fn_801150AC((char*)(Player*)s->o, arg) * 0.033333335f;
    M33 rot;
    M33& r = rot;
    r.SetRotY(s->o->toYaw);
    Vec3f off(side, 0.0f, fwd);
    Vec3f d = off * rot;
    s->o->goal = s->o->target - d;
    s->o->goal.y = s->o->pos.y;
    s->vel = (s->o->goal - s->o->pos) * (1.0f / s->end);
    SetY(s->vel, 0.0f);
    s->turn = WrapPi(s->o->toYaw - s->o->yaw) / s->end;
    s->last = 0.0f;
}
