#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=0,a1+0x38=0x40000000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=0,a1+0x38=0x41200000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=1,a1+0x38=0x40000000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=1,a1+0x38=0x41200000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=5,a1+0x38=0x40000000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=5,a1+0x38=0x41200000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=7,a1+0x38=0x40000000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=7,a1+0x38=0x41200000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=1,a1+0x38=0x40000000,0x803D527C=0x41a00000,a1+0x8dc=0
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=0,a1+0x38=0x40000000,a1+0x8dc=0,a1+0x210=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,0x92606364=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x4a000000
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
struct Mount { char p0[0x1b8]; S32 f1b8; };
struct Npc {
    char p0[0x28]; S32 f28;
    char p2c[8]; Vec3f pos;
    Mtx33 rot; Vec3f vel;
    char p70[0x10]; GP(AnimCtl) model;
    char p84[0x210 - 0x84]; S32 f210; char p214[0x24c - 0x214]; S32 f24c; S32 f250; char p254[0x2a4 - 0x254]; F32 yaw;
    char p2a8[0x32c - 0x2a8]; S32 f32c; char p330[0x374 - 0x330]; S32 f374; S32 f378;
    char p37c[0x534 - 0x37c]; F32 f534;
    char p538[0x77c - 0x538]; S32 damage; char p780[0x7e4 - 0x780]; S32 f7e4;
    char p7e8[0x824 - 0x7e8]; S32 stance; char p828[0x10]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[4]; F32 f848; char p84c[4]; F32 reach;
    char p854[0x868 - 0x854]; S32 f868; S32 f86c; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x908 - 0x8f0]; GP(Npc) target; Vec3f targetPos; F32 dist;
    F32 targetYaw; F32 turn2; char p924[4]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    F32 timeout; char p96c[0xc]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    S32 fa24; S32 fa28; F32 fa2c; F32 fa30; F32 fa34;
    char pa38[0xa7c - 0xa38]; GP(void) group;
    char pa80[4]; Vec3f home; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    char pac4[0x5bf8 - 0xac4]; GP(Mount) mount; char p5bfc[0x6364 - 0x5bfc]; S32 f6364;
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
extern F32 lbl_803D527C[];             // game time
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
void fn_801E8AE8(Npc*, float);
void fn_80205B5C(Npc*, float, float, float);
int fn_80294BF0(void*);
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void Div(Vec3f& v, float d) { v *= 1.0f / d; }
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// Companion flying toward the target at p+0x90c (+2 up): state 0 chases at speed 10, 1 follows until the timer
// +0x968 runs out at speed 8 with y = 0.7, or at half the remaining offset when closer than sqrt(0.1), 5 -> state 3;
// far away (> 1e6) -> state 1; when the owner (p+0x908)->0x6364 is set -> state 2.
extern "C" void fn_800BDEAC(Npc* s)
{
    if (!(s->dist <= 1000000.0f)) {
        fn_800B65C8(s, 1);
        return;
    }
    Vec3f d;
    Vec3f v;
    Zero(v);
    s->SetVel(v);
    s->fa20 = 0;
    fn_801E8AE8(s, 0.0f);
    PORT_TEMP0(Vec3f, hover);
    Zero(hover);
    SetY(hover, -0.5f);
    if (s->busy != 0) return;
    if (s->target->f6364 != 0) {
        fn_800B65C8(s, 2);
        return;
    }
    switch (s->phase) {
    case 0:
        d = s->targetPos;
        AddY(d, 2.0f);
        v = d - s->pos;
        if (s->f210 == 0) fn_80205B5C(s, s->targetYaw, 0.0f, 0.0f);
        if (!(LenSq(v) <= 0.1f)) {
            NormFast(v);
            v = v * 10.0f;
            s->SetVel(v);
        } else {
            s->fa20 = 0;
            fn_801E8AE8(s, 0.0f);
            Zero(v);
            s->SetVel(v);
            s->f210 = 0;
            fn_800B6808(s, 1);
            fn_8023B8C8(s, 0x700, 0, 0, 0);
            s->timeout = lbl_803D527C[0] + 1.0f;
            if (s->effect != 0) fn_80294BF0(s->effect);
            s->effect = fn_80293088("PufferTrail", &s->pos, 0, &hover, 0, 0, 0, 0, -1);
        }
        break;
    case 1:
        if (!(lbl_803D527C[0] >= s->timeout)) {
            d = s->targetPos;
            AddY(d, 2.0f);
            v = d - s->pos;
            if (!(LenSq(v) <= 0.1f)) {
                NormFast(v);
                v = v * 8.0f;
                SetY(v, 0.7f);
                s->SetVel(v);
                Vec3f t = s->target->vel;
                float l = LenSq(t);
                if (!(l <= 64.0f)) v *= l * 0.125f;
            } else {
                Div(v, 2.0f);
                SetY(v, 0.7f);
                s->SetVel(v);
            }
        } else {
            if (s->effect != 0) fn_80294BF0(s->effect);
            s->fa20 = 0;
            fn_801E8AE8(s, 0.0f);
            Zero(v);
            s->SetVel(v);
            fn_800B6808(s, 5);
        }
        break;
    case 5:
        fn_800B65C8(s, 3);
        break;
    }
}
