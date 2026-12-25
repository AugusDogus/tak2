#include "port/types.h"
extern "C" char lbl_8036CF50[];
extern "C" char lbl_8036D058[];
extern "C" char lbl_8036D040[];
struct State;
typedef void (State::*Method)();
// functors bound to a member function of the state; the classes differ only in their vtable
struct Functor { GP(char) vt; GP(State) owner; Method fn; };
struct FunctorA : Functor { void Init(State* o, Method f) { vt = lbl_8036D058; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Method f) { vt = lbl_8036D040; owner = o; fn = f; } };
struct State {
    S32 avatar;
    GP(char) vt;
    char timers[0xec];
    char path[0x10];
    FunctorA onA;
    FunctorB onB, onC;
    void A() asm("fn_80157B38");
    void B() asm("fn_80157384");
    void C() asm("fn_80157404");
};
extern "C" char* fn_80152D40(State*, int, char*);
extern "C" char* fn_80154C30(char*, int, char*);
extern "C" State* fn_80156ED8(State* p, int a, char* b)
{
    fn_80152D40(p, a, b);
    p->vt = lbl_8036CF50;
    fn_80154C30(p->path, a, p->timers);
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->onC.Init(p, &State::C);
    return p;
}
