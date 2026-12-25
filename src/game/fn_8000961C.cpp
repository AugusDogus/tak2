#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Actor;
// Horizontal movement: heading in radians.
struct Move { S32 f0; F32 heading; float Heading() { return heading; } };
struct Mount {
    virtual void Rider_pad0();
    virtual void Rider_pad1();
    virtual void Rider_pad2();
    virtual void Rider_pad3();
    virtual void Rider_pad4();
    virtual Actor* Rider();
};
struct Actor {
    U32 type;
    char p4[0x28 - 4];
    GP(Actor) f28;
    char p2C[8];
    Vec3f pos;
    char p40[0x64 - 0x40];
    char f64[0x98 - 0x64];
    GP(Mount) mount;
    char p9C[0x10c - 0x9c];
    U32 flags;
    char p110[0x210 - 0x110];
    S32 hits;
    char p214[0x2a0 - 0x214];
    Move move;
    char p2A8[0x32c - 0x2a8];
    S32 state;
    char p330[0x374 - 0x330];
    GP(Mount) f374;
    GP(Actor) f378;
    char p37C[0x40c - 0x37c];
    GP(void) states[75];
    S32 f538;
    char p53C[0x6364 - 0x53c];
    GP(Actor) rider;
    int IsA(const TypeId* t) { return (type & t->mask) == t->value; }
};
struct Script { char p0[0xc8]; GP(Actor) self; };
extern "C" {
extern TypeId lbl_803C5E7C[], kClass_Mover[], kClass_Avatar[], kClass_Pickup[];
extern S32 lbl_80405F88;              // random seed
extern U32 lbl_80405708;
extern F32 lbl_80406F88;            // degrees -> radians
extern char gEvents[];           // message dispatcher
Actor* ts_PopInt(void*, void*);
void fn_8008D7F0(void*, void*);
float fn_801CDF4C(S32*);              // random [0, 1)
float sinf(float);
float cosf(float);
int fn_801E4E28(void*, Vec3f*, float);
void fn_80115880(void*, float);
void fn_8010F39C(void*, Vec3f*, float);
int fn_8013D230(void*);
void CEventDispatcher_SendTo(void*, int, int, void*, void*);
}

// Heading 30 degrees to a random side of `ang`.
static inline void Veer(float& ang) {
    if (fn_801CDF4C(&lbl_80405F88) < 0.5f) ang -= lbl_80406F88 * 30.0f;
    else ang += lbl_80406F88 * 30.0f;
}

// Script: knock object arg0 away from the caller (arg1: keep exact heading).
extern "C" void Boar__RammedActor(Script* a, void* b) {
    Actor* o = ts_PopInt(a, b);
    int exact = ts_PopInt(a, b) != 0;
    Actor* self = a->self;
    if (o->IsA(lbl_803C5E7C)) {
        fn_8008D7F0(o, self->f64);
        return;
    }
    if (!o->IsA(kClass_Mover) && !o->IsA(kClass_Avatar)) return;
    if (o->IsA(kClass_Pickup)) return;
    float ang = self->move.Heading();
    if (!exact) Veer(ang);
    Vec3f v(sinf(ang), 0.0f, cosf(ang));
    v *= 5.0f;
    v += o->pos;
    if (o->IsA(kClass_Mover)) {
        fn_801E4E28(o, &v, 5.0f);
        o->f538 = 0;
    } else {
        if (o->state != 0xb) return;
        fn_80115880(o, -0.4f);
        if (o->hits <= 2) fn_8010F39C(o, &v, 3.0f);
        if (fn_8013D230(o->states[o->state]) == 1 && o->rider) {
            // also throw the rider
            ang = self->move.Heading();
            Veer(ang);
            v.Set(sinf(ang), 0.0f, cosf(ang));
            v *= 3.75f;
            v += o->pos;
            CEventDispatcher_SendTo(gEvents, 0x300c8, 0, self, o->rider);
            Actor* rider = o->rider;
            rider->f374 = o->mount;
            if (rider->f374) {
                rider->f28 = rider->f374->Rider();
                rider->f378 = rider->f374->Rider();
                if (lbl_80405708) rider->f378->flags |= lbl_80405708;
            } else {
                rider->f28 = 0;
                rider->f378 = 0;
            }
            fn_801E4E28(o->rider, &v, 8.0f);
            o->rider->f538 = 0;
        }
    }
    CEventDispatcher_SendTo(gEvents, 0x300c8, 0, self, o);
}
