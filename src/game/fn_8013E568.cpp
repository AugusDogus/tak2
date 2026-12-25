#include "port/types.h"
extern "C" char lbl_8036D2A8[];
extern "C" char lbl_8036D3B8[];
extern "C" char lbl_8036D3A0[];
struct State;
typedef void (State::*Method)();
// functors bound to a member function of the state; the two classes differ only in their vtable
struct Functor { GP(char) vt; GP(State) owner; Method fn; };
struct FunctorA : Functor { void Init(State* o, Method f) { vt = lbl_8036D3B8; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Method f) { vt = lbl_8036D3A0; owner = o; fn = f; } };
struct State {
    S32 avatar; GP(char) vt; char p8[0x108]; FunctorA onA; FunctorB onB; S32 x130;
    void A() asm("fn_8013E82C");
    void B() asm("fn_8013E620");
};
extern "C" State* fn_8013DBD8(State*, int, int);
extern "C" State* fn_8013E568(State* p, int a, int b)
{
    fn_8013DBD8(p, a, b);
    p->vt = lbl_8036D2A8;
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->x130 = -1;
    return p;
}
