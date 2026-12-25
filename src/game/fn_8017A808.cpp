#include "port/types.h"
extern "C" {
extern char lbl_8036B560[];               // vtable of this component
extern char lbl_8036B650[];               // vtable of the event handler
extern char lbl_8036D610[], lbl_8036B668[];   // vtables of the listener, base and derived
}
struct State;
typedef void (State::*Handler)();
// functor bound to a member function of the state
struct Functor {
    GP(char) vt;
    GP(State) owner;
    Handler fn;
    void Init(char* v, State* o, Handler f) { vt = v; owner = o; fn = f; }
};
// event listener without a target yet: a null pointer to member is two words copied as one unit
struct ListenerBase {
    S32 next;
    GP(char) vt;
    void Init() { vt = lbl_8036D610; next = 0; }
};
struct Listener : ListenerBase {
    GP(State) target;
    Handler onEvent;
    void Init() { ListenerBase::Init(); vt = lbl_8036B668; target = 0; onEvent = 0; }
};
struct State {
    S32 avatar;
    GP(char) vt;
    char p8[0xf0];
    Listener l;
    S32 x10c, x110;
    Functor onA;
    void A() asm("fn_8017AFB4");
};
extern "C" State* fn_8012A4C8(State*, int, int);   // base component constructor
// Component constructor: base, vtable, an empty listener and one event handler bound to this.
extern "C" State* fn_8017A808(State* p, int a, int b)
{
    fn_8012A4C8(p, a, b);
    p->vt = lbl_8036B560;
    p->l.Init();
    p->onA.Init(lbl_8036B650, p, &State::A);
    return p;
}
