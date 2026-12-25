#include "port/types.h"
extern "C" char lbl_8036C848[];
extern "C" char lbl_8036C950[];
extern "C" char lbl_8036C938[];
struct State;
typedef void (State::*Method)();
// functors bound to a member function of the state; the classes differ only in their vtable
struct Functor { GP(char) vt; GP(State) owner; Method fn; };
struct FunctorA : Functor { void Init(State* o, Method f) { vt = lbl_8036C950; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Method f) { vt = lbl_8036C938; owner = o; fn = f; } };
struct State {
    S32 avatar;
    GP(char) vt;
    char p8[0xec];
    FunctorA onA;
    FunctorB onB, onC;
    void A() asm("fn_80156AD4");
    void B() asm("fn_801565DC");
    void C() asm("fn_801566A4");
};
extern "C" char* fn_80152D40(State*, int, char*);
extern "C" State* fn_80156274(State* p, int a, char* b)
{
    fn_80152D40(p, a, b);
    p->vt = lbl_8036C848;
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->onC.Init(p, &State::C);
    return p;
}
