#include "port/types.h"
struct Ride;
typedef void (Ride::*Handler)();
extern "C" {
extern char lbl_8036CD00[];               // vtable of this component
extern char lbl_8036CE10[], lbl_8036CDF8[];   // vtables of the two event handler kinds
}
// functor bound to a member function of the component
struct Functor {
    GP(char) vt;
    GP(Ride) owner;
    Handler fn;
    void Init(char* v, Ride* o, Handler f) { vt = v; owner = o; fn = f; }
};
struct Ride {
    GP(char) owner;
    GP(char) vt;
    char state[0x108];
    char box[0x10];
    Functor on[6];
    void A() asm("fn_8015ADB0");
    void B() asm("fn_8015AA30");
    void C() asm("fn_8015AAA4");
    void D() asm("fn_8015AB24");
    void E() asm("fn_8015AAEC");
    void G() asm("fn_8015AB6C");
};
extern "C" int fn_8013DBD8(Ride*, char*, U32);      // base component constructor
extern "C" char* fn_80154C30(char* p, char* a, char* b);   // bound box constructor
// Constructor of the animal ride component (owner, id): base component, vtable, the bound box at +0x110 named
// after the owner, and six event handlers at +0x120..+0x170 bound to this.
extern "C" Ride* fn_8015A8D4(Ride* s, char* owner, U32 id)
{
    fn_8013DBD8(s, owner, id);
    s->vt = lbl_8036CD00;
    fn_80154C30(s->box, owner, s->state);
    s->on[0].Init(lbl_8036CE10, s, &Ride::A);
    s->on[1].Init(lbl_8036CDF8, s, &Ride::B);
    s->on[2].Init(lbl_8036CDF8, s, &Ride::C);
    s->on[3].Init(lbl_8036CDF8, s, &Ride::D);
    s->on[4].Init(lbl_8036CDF8, s, &Ride::E);
    s->on[5].Init(lbl_8036CDF8, s, &Ride::G);
    return s;
}
