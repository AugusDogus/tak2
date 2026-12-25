#include "port/types.h"
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct Model { char p0[0xf0]; GP(AnimState) st; char pf4[0x104 - 0xf4]; U32 flags; };
struct Inventory { char p0[0x1b8]; S32 item; int HasItem() { int r = 1; if (item == 0) r = 0; return r; } };
struct Player { char p0[0x5bf8]; GP(Inventory) inv; };
struct Creature {
    char p0[0x34]; Vec3f pos; char p40[0x24]; Vec3f vel;     // +0x64
    char p70[0x10]; GP(Model) model;
    char p84[0x500 - 0x84]; S32 f500;
    char p504[0x838 - 0x504]; F32 range;
    char p83c[0x908 - 0x83c]; GP(Player) target;
    char p90c[0xc]; F32 dist;
    char p91c[0x934 - 0x91c]; S32 phase;
    char p938[0x960 - 0x938]; S32 busy; F32 busyStart; F32 timeout;
    char p96c[0xa20 - 0x96c]; S32 moveOn;
    int Anim() { return model->st->id; }
};
struct Clock { char p0[0x1c]; F32 dt; F32 time; F32 real; };
extern "C" {
extern Clock gTime;               // frame time, game time, real time
void CEnemy_SetState(Creature*, int);            // set state
void fn_800B6808(Creature*, int);            // set action
int fn_800D7AF4(Creature*, float, float, float, float);
void CMover_MoveForward(Creature*, float);
int CActor_StartAnimation(Creature*, int, int, int, int);   // play animation
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float Y(const Vec3f& v) { return v.y; }
// Enemy "pop out of the ground" state: phase 0 waits (still) until the player (p+0x908) is within p+0x838 and not
// busy with an item other than 0x18..0x1a, then plays the emerge animation (if lying in animation 0x900, else goes
// to state 2); phase 1 jumps up at 16 with its landing shadow set up; while the phase-3 animation runs the jump
// decelerates by 30 per second; phase 3 stops and waits one second; phase 5 then goes to state 2.
extern "C" void fn_800BAF70(Creature* p)
{
    Vec3f v(0.0f, 0.0f, 0.0f);
    p->moveOn = 0;
    CMover_MoveForward(p, 0.0f);
    if (p->busy != 0) {
        if (p->phase == 3) {
            v.Set(0.0f, Y(p->vel) - gTime.dt * 30.0f, 0.0f);
            p->vel = v;
        }
        return;
    }
    switch (p->phase) {
    case 0: {
        p->vel = v;
        Inventory* inv = p->target->inv;
        if (inv->HasItem() && inv->item != 0x18 && inv->item != 0x19 && inv->item != 0x1a) return;
        if (!(p->dist >= p->range)) {
            if (p->Anim() == 0x900) {
                CActor_StartAnimation(p, 0xa00, 0, 0, 0);
                p->busy = 1;
                p->busyStart = gTime.time;
                fn_800B6808(p, 1);
            } else {
                CEnemy_SetState(p, 2);
            }
        }
        break;
    }
    case 1:
        fn_800D7AF4(p, 1.0f, 1.0f, 1.0f, -100.0f);
        p->f500 = 0;
        p->model->flags &= ~0x10000000;
        SetY(v, 16.0f);
        p->vel = v;
        p->busy = 1;
        p->busyStart = gTime.time;
        fn_800B6808(p, 3);
        break;
    case 3:
        p->vel = v;
        p->timeout = gTime.real + 1.0f;
        fn_800B6808(p, 5);
        break;
    case 5:
        if (!(p->timeout >= gTime.real)) CEnemy_SetState(p, 2);
        break;
    }
}
