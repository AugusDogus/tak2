#include "port/types.h"
#include "game/vtab.h"
struct Clock { F32 dt, b, c; };
struct Hub { S32 x[10]; };
struct BodyBase { char pad[0x30]; VS8(a) VS3(b) virtual void SetStun(int); };
struct Body : BodyBase { char pad34[0x1f0]; F32 m224; char pad228[0x5ed4]; S32 id; char pad6100[0x270]; F32 stun; };
struct State { GP(Body) b; };
extern "C" {
extern Clock lbl_803D5278;   // frame time
extern Hub gEvents;                        // message dispatcher
int CAvatar_StartAnimation(Body*, int, int, int, int, int);   // start a move
void fn_801CA8D4(Hub*, int, int, Body*);   // post message
}
// Move v toward z by d without overshooting.
static inline void Approach(F32& v, float z, float d)
{
    if (v > z) {
        v -= d;
        if (v < z) v = z;
    } else if (v < z) {
        v += d;
        if (v > z) v = z;
    }
}
// Stun countdown of the body (+0x6370): when it runs out, clear the stun (vtable +0x30, entry 0x60), post message 0xa00a2
// about the body's holder (+0x60fc), start move 0x3700 and reset the body's timer (+0x224).
extern "C" void fn_80131240(State* o)
{
    if (o->b->stun > 0.0f) {
        Approach(o->b->stun, 0.0f, lbl_803D5278.dt);
        if (o->b->stun == 0.0f) {
            int id = o->b->id;
            o->b->SetStun(0);
            fn_801CA8D4(&gEvents, 0xa00a2, id, o->b);
            CAvatar_StartAnimation(o->b, 0x3700, 1, 1, 0, 1);
            o->b->m224 = 3.0f;
        }
    }
}
