#include "port/types.h"
extern "C" {
extern char lbl_8036CAB0[];               // vtable of this component
extern char lbl_8036CBC0[], lbl_8036CBA8[];   // vtables of the two event handler classes
}
struct State;
typedef void (State::*Handler)();
// functors bound to a member function of the state; the two classes differ only in their vtable
struct Functor {
    GP(char) vt;
    GP(State) owner;
    Handler fn;
};
struct FunctorA : Functor { void Init(State* o, Handler f) { vt = lbl_8036CBC0; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Handler f) { vt = lbl_8036CBA8; owner = o; fn = f; } };
struct State {
    S32 avatar;
    GP(char) vt;
    char p8[0x108];
    FunctorA onA;
    FunctorB onB, onC, onD;
    void A() asm("fn_8017CE34");
    void B() asm("fn_8017C678");
    void C() asm("fn_8017C6D0");
    void D() asm("fn_8017C720");
};
extern "C" State* fn_8013DBD8(State*, int, char*);   // base component constructor
// Component constructor: base, vtable and four event handlers bound to this.
extern "C" State* fn_8017C568(State* p, int a, char* b)
{
    fn_8013DBD8(p, a, b);
    p->vt = lbl_8036CAB0;
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->onC.Init(p, &State::C);
    p->onD.Init(p, &State::D);
    return p;
}
