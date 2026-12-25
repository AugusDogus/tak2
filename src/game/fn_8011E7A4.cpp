#include "port/types.h"
extern "C" {
extern char lbl_8036C490[];                   // vtable of this component
extern char lbl_8036C598[], lbl_8036C580[];   // vtables of the two event handler classes
extern const F32 lbl_80406F74;                // pi / 4
}
struct State;
typedef void (State::*Handler)();
// functors bound to a member function of the state; the two classes differ only in their vtable
struct Functor {
    GP(char) vt;
    GP(State) owner;
    Handler fn;
};
struct FunctorA : Functor { void Init(State* o, Handler f) { vt = lbl_8036C598; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Handler f) { vt = lbl_8036C580; owner = o; fn = f; } };
struct State {
    S32 avatar;
    GP(char) vt;
    char p8[0xec];
    FunctorA onA;
    FunctorB onB, onC;
    char p124[0x40];
    F32 f164, f168, f16c, f170, f174, f178, f17c;
    void A() asm("fn_8011EFE4");
    void B() asm("fn_8011E8A0");
    void C() asm("fn_8011E8AC");
};
extern "C" State* fn_80152D40(State*, int, char*);   // base component constructor
// Component constructor: base, vtable, three event handlers bound to this and the tuning defaults.
extern "C" State* fn_8011E7A4(State* p, int a, char* b)
{
    fn_80152D40(p, a, b);
    p->vt = lbl_8036C490;
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->onC.Init(p, &State::C);
    p->f164 = 5.0f;
    p->f168 = -6.0f;
    p->f16c = lbl_80406F74;
    p->f170 = lbl_80406F74 * 0.5f;
    p->f174 = 0.25f;
    p->f178 = lbl_80406F74;
    p->f17c = 5.0f;
    return p;
}
