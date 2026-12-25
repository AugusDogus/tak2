// ppcdiff-run: --sane
#include "port/types.h"
extern "C" {
extern char lbl_8036BC58[];                   // vtable of this component
extern char lbl_8036BD60[], lbl_8036BD48[];   // vtables of the two event handler classes
}
struct State;
typedef void (State::*Handler)();
// functors bound to a member function of the state; the two classes differ only in their vtable
struct Functor {
    GP(char) vt;
    GP(State) owner;
    Handler fn;
};
struct FunctorA : Functor { void Init(State* o, Handler f) { vt = lbl_8036BD60; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Handler f) { vt = lbl_8036BD48; owner = o; fn = f; } };
struct State {
    S32 avatar;
    GP(char) vt;
    char p8[0xec];
    FunctorA onA, onB, onC, onD, onE, onF, onG;
    FunctorB onH;
    void A() asm("fn_801209FC");
    void B() asm("fn_8011F860");
    void C() asm("fn_801209BC");
    void D() asm("fn_80120AA4");
    void E() asm("fn_80120BB4");
    void F() asm("fn_80121EB4");
    void G() asm("fn_80121EB8");
    void H() asm("fn_80121818");
};
extern "C" State* fn_8012A4C8(State*, char*, U32);   // base component constructor
// Component constructor: base, vtable and eight event handlers bound to this.
extern "C" State* fn_8011F294(State* p, char* owner, U32 arg)
{
    fn_8012A4C8(p, owner, arg);
    p->vt = lbl_8036BC58;
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->onC.Init(p, &State::C);
    p->onD.Init(p, &State::D);
    p->onE.Init(p, &State::E);
    p->onF.Init(p, &State::F);
    p->onG.Init(p, &State::G);
    p->onH.Init(p, &State::H);
    return p;
}
