// ppcdiff-run: --sane
#include "port/types.h"
struct Ride;
typedef void (Ride::*Handler)();
extern "C" {
extern char lbl_8036D160[];              // vtable of the component
extern char lbl_8036D290[], lbl_8036D278[];     // vtables of the two event handler kinds
}
// functors bound to a member function of the component; the two classes differ only in their vtable
struct Functor { GP(char) vt; GP(Ride) owner; Handler fn; };
struct FunctorA : Functor { void Init(Ride* o, Handler f) { vt = lbl_8036D290; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(Ride* o, Handler f) { vt = lbl_8036D278; owner = o; fn = f; } };
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned int, void* p) { return p; }
#endif
extern "C" char lbl_8036D610[], lbl_8036D258[];     // vtables of the signal slot (base, final)
// signal connection: base part (link, vtable) and an empty target
struct SlotBase {
    S32 link;
    GP(char) vt;
    SlotBase() { vt = lbl_8036D610; link = 0; }
};
struct Slot : SlotBase {
    GP(Ride) owner;
    Handler fn;
    Slot() { vt = lbl_8036D258; owner = 0; fn = 0; }
};
struct Ride {
    GP(char) owner;
    GP(char) vt;
    char state[0x108];
    char box[0x10];                      // +0x110
    FunctorA onA;                        // +0x120
    FunctorB onB, onC, onD, onE, onF, onG, onH, onI, onJ;
    char slot[0x14];                     // +0x1c0
    void A() asm("fn_801618D0");
    void B() asm("fn_80160B14");
    void C() asm("fn_80160A28");
    void D() asm("fn_80160AC0");
    void E() asm("fn_80160B18");
    void F() asm("fn_80160C28");
    void G() asm("fn_80160C38");
    void H() asm("fn_80160D74");
    void I() asm("fn_80160DCC");
    void J() asm("fn_80160F88");
};
extern "C" int fn_8013DBD8(Ride*, char*, U32);     // base component constructor
extern "C" char* fn_80154C30(char* p, char* a, char* b);
// Constructor of a player component (s) derived from the fn_8013DBD8 base: a link record at +0x110 (owner and
// the component's hook s+8), ten event handlers (s+0x120..s+0x1b0, each a vptr, the component and a member-function
// pointer) and an empty signal slot at +0x1c0. Returns s.
extern "C" Ride* fn_80160770(Ride* s, char* owner, U32 arg)
{
    fn_8013DBD8(s, owner, arg);
    s->vt = lbl_8036D160;
    fn_80154C30(s->box, owner, s->state);
    s->onA.Init(s, &Ride::A);
    s->onB.Init(s, &Ride::B);
    s->onC.Init(s, &Ride::C);
    s->onD.Init(s, &Ride::D);
    s->onE.Init(s, &Ride::E);
    s->onF.Init(s, &Ride::F);
    s->onG.Init(s, &Ride::G);
    s->onH.Init(s, &Ride::H);
    s->onI.Init(s, &Ride::I);
    s->onJ.Init(s, &Ride::J);
    new (s->slot) Slot;
    return s;
}
