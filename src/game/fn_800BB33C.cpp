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
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern F32 lbl_803D527C[];             // game time
void CEnemy_TurnToward(Npc*, Vec3f*);         // in a2=3
void CEnemy_SetState(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
int fn_800D3714(Npc*);
extern S32 lbl_80405F88;               // RNG
float RandRange(S32* seed, float lo, float hi);
void fn_80205B5C(Npc*, float, float, float);
int CActor_StartAnimation(Npc*, int, int, int, int);   // play animation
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
        CActor_StartAnimation(s, 0x100, 0, 0, 0);
        fn_800B6808(s, 1);
        v = s->pos;
        PORT_TEMP(Vec3f, p)(v);
        CEnemy_TurnToward(s, &p);
        s->timeout = lbl_803D527C[0] + 5.0f;
        break;
    }
    case 1:
        if (!(LenSq(s->Pos() - s->home) <= s->range + 50.0f)) {
            CEnemy_SetState(s, 1);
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
            r.x = RandRange(&lbl_80405F88, -1.5f, 1.5f);
            r.y = RandRange(&lbl_80405F88, -1.5f, 1.5f);
            r.z = RandRange(&lbl_80405F88, -1.5f, 1.5f);
            r.Normalize();
            r *= 0.2f;
            v = v + r;
            PORT_TEMP(Vec3f, p)(v);
            CEnemy_TurnToward(s, &p);
        }
        v = s->aim - s->pos;
        v.Normalize();
        if (!(LenSq(s->aim - s->pos) <= 1.0f)) v *= 5.0f;
        else v *= 0.5f;
        s->vel = v;
        fn_80205B5C(s, s->aimYaw, 1.0f, 0.0f);
        break;
    case 5:
        CEnemy_SetState(s, 7);
        break;
    }
}
