#include "port/types.h"
#include "game/vtab.h"
struct TypeId { U32 value, mask; };
struct Event { S32 w[3]; S32 id; S32 w4[2]; };
struct EventProp { char pad[4]; virtual void Set(Event* e); virtual void Get(Event* e); void Send(Event& e) { Set(&e); } void Read(Event& e) { Get(&e); } };
struct Prop { char pad[4]; virtual void Set(S32* v); };
struct Thing {                           // object of the scene
    U32 type;
    char p4[0x108];
    U32 flags;
};
struct Power { char p0[0x1b8]; S32 kind; };
struct Player {
    char p0[0x28];
    GP(Thing) stand;
    char p2c[0x1e4];
    S32 mode;
    char p214[0x1cc];
    GP(Prop) control;
    GP(EventProp) event;
    char p3e8[0x5810];
    GP(Power) power;
    char p5bfc[0x768];
    GP(Thing) carrier;
    void SetControl(int x) { S32 v = x; control->Set(&v); }
    void SetStand(Thing* t) { stand = t; if (t) t->flags |= 0x10000; }
};
struct Ability { char pad[4]; VS5(a) virtual void Enter(); virtual void Leave(); };              // +0x30, +0x38
template <int N> struct Abil : Ability { char body[N - 8]; };
struct Latch : Ability { char p8[0x114]; S32 active; char p120[0x10]; bool Active() { return active != 0; } };
struct State {
    GP(Player) pl;
    char p4[0x634];
    GP(Ability) cur;
    GP(Ability) next;
    Abil<0x348> a640;
    Abil<0x140> a988;
    Abil<0x4d4> aac8;
    Abil<0x138> af9c;
    Latch a10d4;
    Abil<0x178> a1204;
    Abil<0x154> a137c;
    Abil<0x138> a14d0;
    Abil<0x234> a1608;
    Abil<0x21c> a183c;
    Abil<0x18c> a1a58;
    Abil<0x200> a1be4;
    Abil<0x850> a1de4;
    Abil<0x1f0> a2634;
    S32 onGround;
    GP(Thing) ground;
    char p282c[4];
    F32 height;
};
extern "C" {
extern TypeId lbl_803C5DCC[];
int fn_8010A8D0(Ability*, Event*);       // does the event start this state
Thing* fn_8010F4E0(Player*);             // object the player stands on
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
void fn_8013C2A4(State*, Thing*);
}
static inline bool Is(Thing* t, const TypeId* id) { return (t->type & id->mask) == id->value; }
// Player state machine: choose the state object for this frame (s+0x63c = wanted, s+0x638 = current; the states are
// sub-objects of s). A pending event (player's slot +0x3e4) may start the state at +0x1204; standing on an object of
// type lbl_803C5DCC wants +0xf9c; the state at +0x10d4 claims itself through its flag. The ground-movement family
// (+0x640 and the power variants) is re-picked from the active power (pl+0x5bf8 -> +0x1b8). A change calls Leave /
// Enter (only while pl+0x210 <= 2, except into +0x137c). Finally the object stood on is recorded (pl+0x28) and
// flagged. Returns the current state.
extern "C" Ability* fn_8013197C(State* s)
{
    PORT_TEMP0(Event, ev);
    s->pl->event->Read(ev);
    if (ev.id) {
        if (fn_8010A8D0(&s->a1204, &ev)) {
            s->pl->SetControl(0);
            s->onGround = 0;
            fn_8013C2A4(s, 0);
            s->height = 0.0f;
            CActor_SetAnimScriptVarInt(s->pl, "onGround", 0, 0);
            CActor_SetAnimScriptVarInt(s->pl, "underControl", 0, 0);
            s->next = &s->a1204;
        }
        ev.id = 0;
        s->pl->event->Send(ev);
    }
    if (s->ground && Is(s->ground, lbl_803C5DCC)) s->next = &s->af9c;
    if (s->a10d4.Active()) s->next = &s->a10d4;
    if (s->next == &s->a640 || s->next == &s->a1608 || s->next == &s->a1de4 || s->next == &s->a183c ||
        s->next == &s->a1a58 || s->next == &s->a1be4 || s->next == &s->a14d0 || s->next == &s->a2634) {
        int kind = s->pl->power->kind;
        if (kind == 0xa) s->next = &s->a1608;
        else if (kind == 9) s->next = &s->a183c;
        else if (kind == 0xc) s->next = &s->a1a58;
        else if (kind == 0xb) s->next = &s->a1be4;
        else if (kind == 0xe) s->next = &s->a1de4;
        else if (kind == 0x17) s->next = &s->a2634;
        else s->next = &s->a640;
    } else if (s->next == &s->a1204) {
        if (s->pl->power->kind == 0xa) s->next = &s->a1608;
    }
    if (s->next != s->cur && (s->pl->mode <= 2 || s->next == &s->a137c)) {
        s->cur->Leave();
        s->next->Enter();
        s->cur = s->next;
    }
    if (s->cur == &s->a988) s->pl->SetStand(s->pl->carrier);
    else s->pl->SetStand(fn_8010F4E0(s->pl));
    return s->cur;
}
