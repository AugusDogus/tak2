#include "port/types.h"
extern "C" {
extern char lbl_80345088[], lbl_80345198[], lbl_80345180[];
}
struct State;
typedef void (State::*Method)();
// functors bound to a member function of the state; the two classes differ only in their vtable
struct Functor { GP(char) vt; GP(State) owner; Method fn; };
struct FunctorA : Functor { void Init(State* o, Method f) { vt = lbl_80345198; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Method f) { vt = lbl_80345180; owner = o; fn = f; } };
// events that a functor handles
struct Table {
    GP(Functor) a[58];
    void Init(Functor* f, Functor* g) {
        a[0] = f;
        a[12] = f;
        a[15] = f;
        a[57] = g;
    }
};
struct State {
    S32 avatar;
    GP(char) vt;
    Table on;
    char pF0[0x110 - 0x8 - 58 * 4];
    FunctorA onA;
    FunctorB onB;
    void A() asm("fn_80004BDC");
    void B() asm("fn_80004C00");
};
extern "C" State* fn_8013DBD8(State*, int, int);

// state constructor: binds the two functors and enters them in the event table
extern "C" State* fn_8000435C(State* p, int a, int b) {
    fn_8013DBD8(p, a, b);
    p->vt = lbl_80345088;
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->on.Init(&p->onA, &p->onB);
    return p;
}
