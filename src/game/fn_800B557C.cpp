// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0x800,0x92200050=0
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=1
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0,a1+0x34=0x40000000,a1+0x3c=0x40400000,0x92300034=0x40000000,0x9230003c=0x40400000
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0,a1+0x34=0x40000000,a1+0x3c=0x40400000,0x92300034=0x40800000,0x9230003c=0x40400000,a1+0x2a4=0x41200000
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0,a1+0x34=0x40000000,a1+0x3c=0x40400000,0x92300034=0x3f800000,0x9230003c=0x40400000,a1+0x2a4=0xc1200000
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0,a1+0x2a4=0x44fa0000
#include "port/types.h"
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
struct Npc {
    char p0[0x28]; S32 f28;
    char p2c[8]; Vec3f pos;
    char p40[0x24]; Vec3f vel;
    char p70[0x10]; GP(AnimCtl) model;
    char p84[0x2a4 - 0x84]; F32 yaw;
    char p2a8[0x374 - 0x2a8]; S32 f374; S32 f378;
    char p37c[0x534 - 0x37c]; F32 f534;
    char p538[0x7e4 - 0x538]; S32 f7e4;
    char p7e8[0x838 - 0x7e8]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[0xc]; F32 f850;
    char p854[0x870 - 0x854]; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x908 - 0x8f0]; GP(Npc) target; Vec3f goal;
    F32 dist; F32 heading; F32 bearing; S32 targetAnim;
    S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    char p968[0x10]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    char pa24[0xa7c - 0xa24]; GP(void) group;
    char pa80[0x10]; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    int Anim() { return model->st->id; }
};
struct Mode { char p0[0x4c]; U32 flags; S32 f50; int On() { int r = 1; if (f50 == 0) r = 0; return r; } };
struct Game { char p0[0x54a0]; GP(Mode) mode; };
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
float fn_8018C24C(float, float);         // atan2f
Npc* fn_80118788(Vec3f);                 // nearest player
extern GP(Game) lbl_80404EDC;
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
// Refresh a creature's view of its target: the nearest player (+0x908) and its position (+0x90c; replaced by the
// far point (5000, 0, 0) while the game state +0x54a0 has flag 0x800 or +0x50 set), the squared horizontal
// distance (+0x918), the heading to it (+0x91c), the turn still needed from the facing +0x2a4 (+0x920) and the
// target's current animation (+0x924).
extern "C" void fn_800B557C(Npc* s)
{
    Vec3f me = s->pos;
    Vec3f d;
    s->target = fn_80118788(me);
    s->goal = s->target->pos;
    if ((lbl_80404EDC->mode->flags & 0x800) || lbl_80404EDC->mode->On()) s->goal.Set(5000.0f, 0.0f, 0.0f);
    d = s->goal - me;
    s->dist = d.x * d.x + d.z * d.z;
    s->heading = Atan2(d.x, d.z);
    s->bearing = WrapPi(s->yaw - s->heading);
    s->targetAnim = s->target->Anim();
}
