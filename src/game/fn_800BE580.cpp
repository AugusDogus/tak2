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
    char p538[0x77c - 0x538]; S32 damage; char p780[0x7e4 - 0x780]; S32 f7e4;
    char p7e8[0x824 - 0x7e8]; S32 stance; char p828[0x10]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[0xc]; F32 reach;
    char p854[0x868 - 0x854]; S32 f868; S32 f86c; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x908 - 0x8f0]; GP(Npc) target; Vec3f targetPos; F32 dist;
    char p91c[0xc]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    F32 timeout; char p96c[0xc]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    S32 fa24; S32 fa28; F32 fa2c; F32 fa30; F32 fa34;
    char pa38[0xa7c - 0xa38]; GP(void) group;
    char pa80[4]; Vec3f home; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    const Vec3f& Pos() const { return pos; }
    const Vec3f& Aim() const { return aim; }
    int Anim() { return model->st->id; }
};
extern "C" {
extern F32 lbl_803D527C[];             // game time
void CEnemy_TurnToward(Npc*, Vec3f*);
void CEnemy_SetState(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
int fn_800D5BC8(Npc*, float);
int fn_800D829C(void*, Npc*, int);
int fn_800DA1A0(void*, Npc*, Vec3f*);
void fn_800DA1F0(void*, Npc*);
void CMover_MoveForward(Npc*, float);
int CActor_StartAnimation(Npc*, int, int, int, int);   // play animation
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
extern "C" void fn_800BE580(Npc* s)
{
    if (s->busy != 0) return;
    PORT_TEMP0(Vec3f, t);
    if (s->group != 0 && s->drop == 0) {
        if (fn_800D829C(s->group, s, 1) == 0) {
            CEnemy_SetState(s, 8);
            return;
        }
        fn_800DA1A0(s->group, s, &t);
    } else {
        t = s->targetPos;
    }
    if (!(LenSq(s->Pos() - s->aim) > 2.0f)) {
        s->drop = 1;
        t = s->targetPos;
    }
    {
        PORT_TEMP(Vec3f, p)(t);
        CEnemy_TurnToward(s, &p);
    }
    switch (s->phase) {
    case 0:
        s->drop = 0;
        s->fa30 = s->aimYaw;
        s->fa28 = 1;
        if (s->stance != 0) {
            fn_800B6808(s, 1);
            break;
        }
        s->fa34 = __builtin_fabsf(s->turn) * 0.11111111f;
        CActor_StartAnimation(s, 0x400, 1, 0, 0);
        fn_800B6808(s, 1);
        s->busy = 1;
        s->busyStart = lbl_803D527C[0];
        break;
    case 1:
        if (fn_800D5BC8(s, 1.0f) == 0) {
            if (s->stance == 0) {
                if (s->Anim() != 0x300) CActor_StartAnimation(s, 0x300, 0, 0, 0);
                s->fa20 = 1;
                s->fa2c = 4.83f;
            } else {
                if (s->Anim() != 0x200) CActor_StartAnimation(s, 0x200, 0, 0, 0);
                s->fa20 = 1;
                s->fa2c = 4.83f;
            }
        } else {
            if (s->stance == 0) CActor_StartAnimation(s, 0x1c00, 0, 0, 0);
            else CActor_StartAnimation(s, 0x100, 0, 0, 0);
            CMover_MoveForward(s, 0.0f);
            s->fa20 = 0;
        }
        s->fa30 = s->aimYaw;
        s->fa28 = 1;
        s->fa34 = 0.0f;
        s->fa24 = 1;
        if (!(s->dist > s->reach)) {
            if (s->stance != 0) {
                CEnemy_SetState(s, 3);
                t.Set(0.0f, 0.0f, 0.0f); s->vel = t;
                s->fa20 = 0;
            } else {
                CActor_StartAnimation(s, 0x1700, 0, 0, 0);
                t.Set(0.0f, 0.0f, 0.0f); s->vel = t;
                s->fa20 = 0;
                fn_800B6808(s, 5);
                s->busy = 1;
                s->busyStart = lbl_803D527C[0];
            }
        } else if (!(s->dist <= 250.0f)) {
            if (s->group != 0) fn_800DA1F0(s->group, s);
            s->fa2c = 0.0f;
            s->fa20 = 0;
            CMover_MoveForward(s, 0.0f);
            s->startPos = s->home;
            CEnemy_SetState(s, 1);
        } else if (!(__builtin_fabsf(s->Pos().y - s->Aim().y) <= 1.0f)) {
            Vec3f a = s->pos;
            Vec3f b = s->aim;
            SetY(a, 0.0f);
            SetY(b, 0.0f);
            if (!(LenSq(a - b) > s->reach)) {
                if (s->stance == 0) CActor_StartAnimation(s, 0xd00, 0, 0, 0);
                else CActor_StartAnimation(s, 0x100, 0, 0, 0);
                CMover_MoveForward(s, 0.0f);
                s->fa20 = 0;
            }
        }
        break;
    case 5:
        CEnemy_SetState(s, 3);
        break;
    }
}
