#include "port/types.h"
#include "math/vec.h"
struct Creature;
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x21c - 0x40]; F32 m21c; char pad220[0x32c - 0x220]; S32 m32c; const Vec3f& Pos() const { return pos; } };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    char pad0[0x34]; Vec3f pos;            // +0x34
    Mtx33 rot; Vec3f vel;                  // +0x40, +0x64
    char pad70[0x10]; GP(Model) model;     // +0x80
    char pad84[0x24c - 0x84]; S32 m24c, m250;
    char pad254[0x534 - 0x254]; F32 m534;
    char pad538[0x77c - 0x538]; S32 hold;  // +0x77c
    char pad780[0x824 - 0x780]; S32 stance;
    char pad828[8]; F32 health; F32 m834, giveUp, m83c, far;  // +0x830
    char pad844[0x850 - 0x844]; F32 reach; // +0x850
    char pad854[0x868 - 0x854]; S32 m868, m86c, m870;
    char pad874[0x898 - 0x874]; S32 m898; char pad89c[0x8dc - 0x89c]; GP(void) effect;   // +0x8dc
    char pad8e0[0x908 - 0x8e0]; GP(Target) target;
    Vec3f goal;                            // +0x90c
    F32 dist;                              // +0x918
    F32 yaw, turn;                         // +0x91c
    char pad924[4]; S32 state, prevState, m930, phase;   // +0x928
    char pad938[0x944 - 0x938]; S32 event; // +0x944
    F32 volume; GP(Creature) partner; F32 stateTime;     // +0x948
    Vec3f effectPos; S32 running; F32 since, until;      // +0x954
    char pad96c[4]; S32 armed; char pad974[4];           // +0x970
    Vec3f grab; F32 goalYaw, goalTurn, goalDistSq;       // +0x978
    GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[4]; GP(void) group; char pada80[4]; Vec3f home, startPos;   // +0xa7c, +0xa84, +0xa90
    char pada9c[0xac4 - 0xa9c]; S32 mac4;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    const Vec3f& Goal() const { return goal; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
extern F32 lbl_803D5278[], lbl_803D527C[], lbl_803D5280[];   // frame time, game times
int CActor_StartAnimation(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void CEnemy_SetState(Creature*, int);                       // set state
}
extern "C" {
void CEnemy_TurnToward(Creature*, Vec3f*);       // set move goal
}
// Enemy "back away" state: while the threat (distance p+0x918) is within 81 it keeps a goal 10 units away from the
// point p+0x90c on its own side and runs (speed 4.5); beyond that it plays its settle animation and ends. A grabbed
// enemy (p+0x870) drops to state 0x10 at once.
extern "C" void fn_800BF974(Creature* p)
{
    if (p->m870) {
        p->event = 1;
        CEnemy_SetState(p, 0x10);
        return;
    }
    switch (p->phase) {
    case 0:
        CActor_StartAnimation(p, 0x300, 0, 0, 0);
        fn_800B6808(p, 1);
        break;
    case 1:
        if (!(p->dist >= 81.0f)) {
            Vec3f d;
            d = p->Pos() - p->goal;
            d.Normalize();
            d = d * 10.0f;
            d = d + p->goal;
            {
                PORT_TEMP(Vec3f, at)(d);
                CEnemy_TurnToward(p, &at);
            }
            p->moveOn = 1;
            p->aimOn = 1;
            p->aimYaw = p->goalYaw;
            p->aimPitch = 0.0f;
            p->speed = 4.5f;
            p->turnOn = 1;
        } else {
            CActor_StartAnimation(p, 0x400, 0, 0, 0);
            fn_800B6808(p, 5);
            p->running = 1;
            p->since = lbl_803D527C[0];
        }
        break;
    case 5:
        CEnemy_SetState(p, 1);
        break;
    }
}
