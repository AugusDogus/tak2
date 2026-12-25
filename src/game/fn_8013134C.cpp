#include "port/types.h"
// ppcdiff: vstk=0 vfill=3
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId { U32 value, mask; };
struct Hit {
    S32 obj;
    S32 sub;
    Vec3f pos;
    Vec3f nrm;
    S16 mat;
    U8 surf;
    F32 t;
    S32 prim, owner, hasCol;
    F32 shade;
    Vec3f col;
    void Clear() { sub = 0; }
};
struct Event { S32 w[3]; S32 id; S32 w4[2]; };
struct EventProp { char pad[4]; virtual void Set(Event* e); virtual void Get(Event* e); void Send(Event& e) { Set(&e); } void Read(Event& e) { Get(&e); } };
struct GroundProbe { char pad[4]; virtual void P0(); virtual void Probe(Hit* h); };
struct Prop { char pad[4]; virtual void Set(S32* v); virtual void Get(S32* v); };
struct Thing {                           // object of the scene
    U32 type;
    char p4[0x108];
    U32 flags;
};
struct Power { char p0[0x1b8]; S32 kind; };
struct Tuning { char p0[0x110]; F32 f110; char p114[0x1c]; };      // copied by fn_8000FC28
struct TuningSet { char p0[0x10d4]; Tuning t; };
struct Rig { char p0[0x70]; char parts[4]; };
struct Player {
    char p0[0x28];
    GP(Thing) stand;
    char p2c[8];
    Vec3f pos;
    char p40[0x24];
    Vec3f vel;
    char p70[0x16c];
    U32 flags;
    char p1e0[0x18c];
    F32 yaw;
    char p370[0x4c];
    GP(Prop) onGround;
    GP(GroundProbe) probe;
    char p3c4[0x1c];
    GP(Prop) control;
    GP(EventProp) event;
    char p3e8[0x50];
    GP(TuningSet) tuning;
    char p43c[0x5788];
    GP(Rig) rig;
    char p5bc8[0x30];
    GP(Power) power;
    char p5bfc[0x768];
    GP(Thing) carrier;
    void SetStand(Thing* t) { stand = t; if (t) t->flags |= 0x10000; }
};
struct AbilityBase { char pad[4]; VS5(a) virtual void Enter(); virtual void Leave(); };       // +0x30, +0x38
struct Ability : AbilityBase { char p8[0xfc]; S32 f104; };
template <int N> struct Abil { char body[N]; operator Ability*() { return (Ability*)this; } };
struct State {
    GP(Player) pl;
    char p4[0x634];
    GP(Ability) cur;
    GP(Ability) next;
    Abil<0x348> a640;
    Abil<0x140> a988;
    Abil<0x4d4> aac8;
    Abil<0x138> af9c;
    Abil<0x130> a10d4;
    Abil<0x178> a1204;
    Abil<0x154> a137c;
    Abil<0x138> a14d0;
    Abil<0x234> a1608;
    Abil<0x21c> a183c;
    Abil<0x18c> a1a58;
    Abil<0x200> a1be4;
    Abil<0x850> a1de4;
    Abil<0x1b8> a2634;
    F32 goal;
    char p27f0[0x10];
    F32 f2800;
    char p2804[8];
    S32 f280c, f2810;
    char p2814[0x10];
    S32 onGround;
    GP(Thing) ground;
    char p282c[4];
    F32 height;
    Vec3f n;
    char p2840[4];
    Vec3f pos;
    char p2850[0x60];
    Vec3f push;
    char p28bc[4];
    S32 f28c0, f28c4, f28c8, f28cc;
    char p28d0[4];
    S32 f28d4;
    F32 f28d8;
    char p28dc[0xc];
    F32 fallSpeed;
    char p28ec[0x6c];
    S32 f2958;
    char p295c[0xc];
    S32 locked;
    S32 f296c;
    F32 f2970;
};
extern "C" {
extern TypeId lbl_803C5DCC[];
int fn_8010A8D0(Ability*, Event*);       // does the event start this state
void fn_8013C2A4(State*, S32);
void fn_8013C37C(State*, Hit*);
void fn_80138B2C(State*);
Thing* fn_8010F4E0(Player*);             // object the player stands on
char* fn_8021467C(void*, int);
int fn_8000FC28(Tuning*, Tuning*);
void fn_800FE834(char*, int, float);
void fn_801150F4(Player*, const char*, int, int);
void fn_8011512C(Player*, const char*, float, int);
}
static inline bool Is(Thing* t, const TypeId* id) { return (t->type & id->mask) == id->value; }
static inline int Bool(int v) { int r = 0; if (v) r = 1; return r; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Reset the controller state p and pick the active mode block (+0x638); returns it.
extern "C" Ability* fn_8013134C(State* s)
{
    s->f28d4 = 0;
    s->f28d8 = 0.0f;
    s->pos = s->pl->pos;
    s->goal = s->pl->yaw;
    PORT_TEMP0(Event, ev);
    int started = 0;
    s->pl->event->Read(ev);
    if (ev.id) started = fn_8010A8D0(s->a1204, &ev);
    PORT_TEMP(S32, ctl) = 1;
    if (!started) s->pl->onGround->Get(&s->onGround);
    else s->onGround = 0;
    if (s->onGround) {
        PORT_TEMP0(Hit, h);
        h.Clear();
        s->pl->probe->Probe(&h);
        if (h.surf == 0xff || !(h.nrm.y >= 1e-6f)) {
            s->onGround = 0;
        } else {
            fn_8013C2A4(s, h.sub);
            fn_8013C37C(s, &h);
            s->pl->control->Set(&ctl);
        }
    }
    if (!s->onGround) {
        fn_8013C2A4(s, 0);
        s->height = 0.0f;
        s->pl->control->Get(&ctl);
    }
    if (s->locked) {
        ctl = 0;
        s->locked = 0;
    }
    Zero(s->push);
    s->f2800 = 0.0f;
    s->fallSpeed = s->pl->vel.y;
    s->f296c = -1;
    s->f2970 = 0.0f;
    s->f28c0 = 0;
    s->f28c4 = 0;
    s->f28c8 = 0;
    s->f28cc = 0;
    s->f280c = 0;
    s->f2810 = 0;
    if (s->pl->flags & 2) {
        char* part = fn_8021467C(s->pl->rig->parts, 10);
        PORT_TEMP0(Tuning, t);
        fn_8000FC28(&t, &s->pl->tuning->t);
        fn_800FE834(part, 0, t.f110);
    }
    s->pl->flags &= ~2;
    fn_80138B2C(s);
    if (started) {
        ctl = 0;
        s->pl->control->Set(&ctl);
        s->next = s->a1204;
    } else if (s->ground && Is(s->ground, lbl_803C5DCC)) s->next = s->af9c;
    else if (!ctl) s->next = s->a137c;
    else {
        int kind = s->pl->power->kind;
        if (kind == 0xa) s->next = s->a1608;
        else if (kind == 9) s->next = s->a183c;
        else if (kind == 0xc) s->next = s->a1a58;
        else if (kind == 0xb) s->next = s->a1be4;
        else if (kind == 0xe) s->next = s->a1de4;
        else if (kind == 0x17) s->next = s->a2634;
        else s->next = s->a640;
    }
    s->cur = s->next;
    fn_801150F4(s->pl, "onGround", Bool(s->onGround), 0);
    fn_801150F4(s->pl, "underControl", Bool(ctl), 0);
    fn_8011512C(s->pl, "turnRate", 0.0f, 0);
    fn_8011512C(s->pl, "longitudinalSpeed", 0.0f, 0);
    fn_8011512C(s->pl, "verticalSpeed", 0.0f, 0);
    fn_801150F4(s->pl, "jujuOn", 0, 0);
    s->f2958 = 0;
    s->cur->Enter();
    s->cur->f104 = 0;
    if (s->cur == s->a988) s->pl->SetStand(s->pl->carrier);
    else s->pl->SetStand(fn_8010F4E0(s->pl));
    return s->cur;
}
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_8010A8D0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
