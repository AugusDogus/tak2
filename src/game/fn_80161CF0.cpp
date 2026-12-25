// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=1 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=4 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=6 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xa PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xb PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xe PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xf PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x11 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x14 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x16 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x29 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x2c PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=2 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=5 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=7 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=9 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xc PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0xd PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x10 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x12 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x15 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x17 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x28 PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x2a PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x2d PPC_RET=fn_80099780=0x92100000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92010000,0x92010004=0x29 PPC_RET=fn_80099780=0
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
struct Ride;
typedef void (Ride::*Handler)();
extern "C" {
extern char lbl_8036C720[];              // vtable of the component
extern char lbl_8036C830[], lbl_8036C818[];     // vtables of the two event handler kinds
extern char lbl_803D613C[];
}
struct Mode { S32 f0; S32 level; };
struct World { char pad[0x3a0]; GP(Mode) mode; };
struct Rig { char pad[4]; U8 flags; };
struct Model { char pad[0xfc]; GP(Rig) rig; };
struct Flags {
    U32 v;
    Flags(const Flags& o) : v(o.v) {}
    void operator|=(const Flags& o) { v |= o.v; }
};
extern "C" Flags lbl_80405BE8, lbl_80405C24;   // collision flag bits
struct Prop { char pad[0x10]; Flags mask; char pad14[8]; Flags layer; char pad20[0x60]; GP(Model) model; };
struct Files;
extern "C" char* fn_80190DEC(char*, const char*);   // strcpy
extern "C" int fn_801CB128(Files*, const char* path);
struct Files {
    GP(char) dir;
    char pad4[0x20];
    void GetDir(char* d) { fn_80190DEC(d, dir); }

};
extern "C" {
extern GP(World) lbl_80404F64;           // game globals
extern Files lbl_803D53E4;               // file system (+0 current directory)
Prop* fn_80099780(const char*, const char*, const char*, const char*, char*, float, int);   // create a prop object
int fn_8013DBD8(Ride*, char*, U32);      // base component constructor
void fn_80204A04(Prop*);
int fn_8023B99C(Prop*, const char*);     // bone index
void fn_802AB940(Model*, int, const char*, int);
}
// functors bound to a member function of the component; the two classes differ only in their vtable
struct Functor { GP(char) vt; GP(Ride) owner; Handler fn; };
struct FunctorA : Functor { void Init(Ride* o, Handler f) { vt = lbl_8036C830; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(Ride* o, Handler f) { vt = lbl_8036C818; owner = o; fn = f; } };
struct Hooks { char pad[0x30]; GP(Functor) h30; char pad34[0x38]; GP(Functor) h6c; char pad70[0x74]; GP(Functor) he4; char pade8[0x20]; };
struct Ride {
    GP(char) owner;
    GP(char) vt;
    Hooks hooks;
    FunctorA onA, onB, onC;              // +0x110
    FunctorB onD;
    S32 state;
    GP(Prop) prop;                       // +0x154
    char pad158[0x34];
    S32 used;                            // +0x18c
    char pad190[0x14];
    U8 bone;                             // +0x1a4
    void A() asm("fn_80163C28");
    void B() asm("fn_80163DAC");
    void C() asm("fn_80163EFC");
    void D() asm("fn_80163F9C");
};
static inline int Level() { return lbl_80404F64->mode->level; }
// Constructor of a player move component (s): four state objects (s+0x110..s+0x140) wired into the component's
// state links; in the levels that use it (s+0x18c) its prop object (s+0x154) is created from the root directory, set
// up for collision, its bone index kept (s+0x1a4), and in level 0x29 its animation 3 loaded with the model's
// flag byte temporarily raised.
extern "C" Ride* fn_80161CF0(Ride* s, char* owner, U32 arg)
{
    fn_8013DBD8(s, owner, arg);
    s->vt = lbl_8036C720;
    s->onA.Init(s, &Ride::A);
    s->onB.Init(s, &Ride::B);
    s->onC.Init(s, &Ride::C);
    s->onD.Init(s, &Ride::D);
    Hooks* h = &s->hooks;
    h->h6c = &s->onA;
    h->h30 = &s->onB;
    h->he4 = &s->onD;
    switch (Level()) {
    case 1: case 4: case 6: case 0xa: case 0xb: case 0xe: case 0xf: case 0x11: case 0x14: case 0x16: case 0x29: case 0x2c:
        s->used = 1;
        break;
    default:
        s->used = 0;
        break;
    }
    s->prop = 0;
    if (s->used) {
        char saved[0x100];
        lbl_803D53E4.GetDir(saved);
        fn_801CB128(&lbl_803D53E4, "");
        s->prop = fn_80099780("flea", "jibolbaflea", "", "environ\\flea\\flea.adb", lbl_803D613C, 0.0f, -1);
        fn_801CB128(&lbl_803D53E4, saved);
        if (s->prop) {
            fn_80204A04(s->prop);
            s->prop->layer = lbl_80405BE8;
            s->prop->mask |= lbl_80405C24;
            s->bone = fn_8023B99C(s->prop, "pelvis");
            if (Level() == 0x29) {
                U8 old = s->prop->model->rig->flags;
                s->prop->model->rig->flags |= 2;
                fn_802AB940(s->prop->model, 3, "bIsDinkyFleaGame", 1);
                s->prop->model->rig->flags = old;
            }
        }
    }
    return s;
}
