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
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
int CEnemy_TurnToward(Npc*, Vec3f*);         // in a2=3
int CEnemy_SetState(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
void fn_80205B5C(Npc*, float, float, float);
int CActor_StartAnimation(Npc*, int, int, int, int);   // play animation
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Enemy "return to post" state: walks (animation 0x100) at speed 3 toward its post (o+0x978) until within o+0x850
// (squared), then action 5 -> state 3. While it carries something (o+0x870) it keeps facing the target point
// (o+0x90c, +0.5) and falls back to state 1 when the target is more than 1.25 times o+0x838 away.
extern "C" void fn_800BCC28(Npc* s)
{
    if (s->busy != 0) return;
    Vec3f d;
    switch (s->phase) {
    case 0:
        CActor_StartAnimation(s, 0x100, 0, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (s->f870 != 0) {
            Vec3f t = s->targetPos;
            t.y = Y(s->targetPos) + 0.5f;
            PORT_TEMP(Vec3f, p)(t);
            CEnemy_TurnToward(s, &p);
            if (!(s->dist <= s->range * 1.25)) {
                CEnemy_SetState(s, 1);
                return;
            }
        }
        if (!(LenSq(s->aim - s->Pos()) <= s->reach)) {
            d = s->aim - s->pos;
            d.Normalize();
            s->SetVel(d * 3.0f);
            fn_80205B5C(s, s->aimYaw, 1.0f, 0.0f);
        } else {
            fn_800B6808(s, 5);
            d.Set(0.0f, 0.0f, 0.0f);
            s->vel = d;
        }
        break;
    case 5:
        CEnemy_SetState(s, 3);
        break;
    }
}
