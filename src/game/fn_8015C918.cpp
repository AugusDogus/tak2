#include "port/types.h"
struct Ride;
typedef void (Ride::*Handler)();
struct Prop { char pad[4]; virtual void Read(F32* out); };
struct Player { char pad[0x3fc]; GP(void) slot; char pad400[0x614c - 0x400]; S32 used[15]; };
struct Functor { GP(char) vt; GP(Ride) owner; Handler fn; };
struct Slot {
    S32 link;
    GP(char) vt;
    GP(Ride) owner;
    Handler fn;
    void Set(Ride* o, Handler f) { fn = f; owner = o; }
};
struct State {
    GP(Functor) f0;
    char pad4[0x2c];
    GP(Functor) f30; GP(Functor) f34;
    char pad38[0x1c];
    GP(Functor) f54; GP(Functor) f58;
    char pad5c[0x88];
    GP(Functor) fe4;
};
struct Ride {
    GP(Player) owner;
    GP(char) vt;
    State state;
    char padf0[0x110 - 0xf0];
    Functor onA, onB, onC, onD, onE, onF, onG;
    Slot slot;
    char pad194[0x1a8 - 0x194];
    F32 f1a8, f1ac, f1b0, f1b4, f1b8, f1bc, f1c0;
    U32 flags;                           // +0x1c4
    S32 w1c8, w1cc;
    void Val() asm("fn_8015DE8C");
};
extern "C" void fn_8015C918(Ride* p)
{
    State& st = p->state;
    st.f0 = &p->onB;
    st.f54 = &p->onF;
    st.f58 = &p->onG;
    st.f30 = &p->onE;
    st.f34 = &p->onD;
    st.fe4 = &p->onA;
    p->slot.Set(p, &Ride::Val);
    p->owner->slot = &p->slot;
    p->w1cc = 0;
    p->flags &= ~0x40000000;
    for (int i = 0; i < 15; i++) p->owner->used[i] = 0;
    p->w1c8 = 0;
    p->f1a8 = 0.0f;
    p->f1ac = 0.0f;
    p->f1b0 = 0.0f;
    p->f1bc = 0.5f;
    ((Prop*)(void*)p->owner->slot)->Read(&p->f1b0);
}
