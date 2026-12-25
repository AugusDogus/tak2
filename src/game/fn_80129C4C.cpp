#include "port/types.h"
#include "game/vtab.h"
struct State;
typedef void (State::*Handler)();
// functor bound to a member function of the state
struct Functor {
    GP(char) a, b;
    GP(State) owner;
    Handler fn;
    void Init(State* o, Handler f) { owner = o; fn = f; }
};
struct Prop { char p0[4]; virtual void Set(S32*); };
struct Player {
    char p0[0x3d8];
    GP(Functor) onA;
    GP(Functor) onB;
    void SetB(int x) { S32 v = x; ((Prop*)(Functor*)onB)->Set(&v); }
};
struct Sub { char p[0x4f8]; };
struct State {
    GP(Player) pl;
    char p4[4];
    GP(Sub) cur; GP(Sub) next;
    Sub sub;
    Functor fa; char p51c[4];
    Functor fb;
    void A() asm("fn_8012A27C");
    void B() asm("fn_8012A32C");
};
extern "C" void fn_8011F434(Sub*);
// Binds the two handlers of the state to the player and resets its sub-state.
extern "C" void fn_80129C4C(State* p)
{
    p->fa.Init(p, &State::A);
    p->pl->onA = &p->fa;
    p->fb.Init(p, &State::B);
    p->pl->onB = &p->fb;
    p->pl->SetB(0);
    fn_8011F434(&p->sub);
    p->cur = &p->sub;
    p->next = &p->sub;
}
