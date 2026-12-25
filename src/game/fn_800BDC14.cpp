#include "port/types.h"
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
};
extern "C" {
extern F32 lbl_80406F88;               // pi / 180
extern F32 lbl_803D527C[];             // game time
void CEnemy_SetState(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
float fn_800D6CFC(Npc*);
int fn_800D6D10(Npc*, float, float, float);
int fn_800D6D30(Npc*, float, float, float);
int fn_800D6D54(Npc*, float, float);
int CActor_StartAnimation(Npc*, int, int, int, int);   // play animation
}
// Flying enemy approach state (distance to the target p+0x918, bearing error p+0x920): beyond the give-up range
// (p+0x848) it plays animation 0xd00 and goes to state 2; in the far band (beyond p+0x840) and the middle band
// (beyond p+0x850) it flies in, faster when facing the target within 90 degrees; in the near band it keeps closing
// while more than 45 degrees off and otherwise ends the approach (action 5). A climbing enemy (vy > 0.1) gets
// gravity -9. Action 5 leads to state 3.
extern "C" void fn_800BDC14(Npc* s)
{
    if (s->busy != 0) return;
    s->fa28 = 1;
    s->fa30 = s->targetYaw;
    switch (s->phase) {
    case 0:
        fn_800B6808(s, 1);
        break;
    case 1:
        if (!(s->dist <= s->f848)) {
            CActor_StartAnimation(s, 0xd00, 0, 0, 0);
            s->busy = 1;
            s->busyStart = lbl_803D527C[0];
            CEnemy_SetState(s, 2);
            return;
        }
        if (!(s->dist <= s->nearRange)) {
            if (!(__builtin_fabsf(s->turn2) >= lbl_80406F88 * 90.0f)) fn_800D6D10(s, 2.0f, 0.05f, fn_800D6CFC(s));
            else fn_800D6D30(s, 1.5f, 0.75f, fn_800D6CFC(s));
            fn_800D6D54(s, 1.0f, 3.0f);
        } else if (!(s->dist <= s->reach)) {
            if (!(__builtin_fabsf(s->turn2) >= lbl_80406F88 * 90.0f)) fn_800D6D10(s, 5.0f, 0.05f, fn_800D6CFC(s));
            else fn_800D6D30(s, 2.0f, 0.7f, fn_800D6CFC(s));
            fn_800D6D54(s, 1.0f, 5.0f);
        } else if (!(__builtin_fabsf(s->turn2) <= lbl_80406F88 * 45.0f)) {
            fn_800D6D10(s, 6.0f, 0.5f, fn_800D6CFC(s));
            s->fa34 = 0.25f;
        } else {
            fn_800B6808(s, 5);
        }
        if (!(s->vel.y <= 0.1f)) s->f534 = -9.0f;
        break;
    case 5:
        CEnemy_SetState(s, 3);
        break;
    }
}
