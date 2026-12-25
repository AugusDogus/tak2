#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0x42c80000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0 PPC_RET=fn_800D3714=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0 PPC_RET=fn_800D3714=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0x42c80000,a1+0xa84=0x42c80000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0x42c80000,a1+0x978=0x3f000000,0x92600034=0,0x92600038=0,0x9260003c=0,0x92600040=0,0x92600044=0,0x92600048=0,0x9260004c=0,0x92600050=0,0x92600054=0,0x92600058=0,0x9260005c=0,0x92600060=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0x42c80000,a1+0x978=0,a1+0x34=0,0x92600034=0,0x92600038=0,0x9260003c=0,0x92600040=0,0x92600044=0,0x92600048=0,0x9260004c=0,0x92600050=0,0x92600054=0,0x92600058=0,0x9260005c=0,0x92600060=0 PPC_RETF=fn_801CDFCC=0.0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=5
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=3
// ppcdiff-run: PPC_POKE=a1+0x960=1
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
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern F32 lbl_803D527C[];             // game time
void fn_800B5820(Npc*, Vec3f*);         // in a2=3
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
int fn_800D3714(Npc*);
extern S32 lbl_80405F88;               // RNG
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_80205B5C(Npc*, float, float, float);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Wander/idle state machine for a creature (p+0x934 state: 0 enter, 1 wander, 5 leave). State 1 steers toward a
// point 2.75 up / 3 back from the leader p+0x908 (jittered by a random 0.2 offset), then sets the move vector
// p+0x64 toward the goal p+0x978 (length 5 when farther than 1, else 0.5).
extern "C" void fn_800BB33C(Npc* s)
{
    if (s->busy != 0) return;
    Vec3f v;
    Vec3f r;
    switch (s->phase) {
    case 0: {
        fn_8023B8C8(s, 0x100, 0, 0, 0);
        fn_800B6808(s, 1);
        v = s->pos;
        PORT_TEMP(Vec3f, p)(v);
        fn_800B5820(s, &p);
        s->timeout = lbl_803D527C[0] + 5.0f;
        break;
    }
    case 1:
        if (!(LenSq(s->Pos() - s->home) <= s->range + 50.0f)) {
            fn_800B65C8(s, 1);
            return;
        }
        if (!(lbl_803D527C[0] <= s->timeout)) {
            s->timeout = lbl_803D527C[0] + 5.0f;
            if (fn_800D3714(s) != 0) {
                fn_800B6808(s, 5);
                return;
            }
        }
        v.Set(0.0f, 2.75f, -3.0f);
        v = v * s->target->rot;
        v = v + s->target->pos;
        if (!(LenSq(v - s->pos) <= 0.1)) {
            Zero(r);
            r.x = fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f);
            r.y = fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f);
            r.z = fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f);
            r.Normalize();
            r *= 0.2f;
            v = v + r;
            PORT_TEMP(Vec3f, p)(v);
            fn_800B5820(s, &p);
        }
        v = s->aim - s->pos;
        v.Normalize();
        if (!(LenSq(s->aim - s->pos) <= 1.0f)) v *= 5.0f;
        else v *= 0.5f;
        s->vel = v;
        fn_80205B5C(s, s->aimYaw, 1.0f, 0.0f);
        break;
    case 5:
        fn_800B65C8(s, 7);
        break;
    }
}
