// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=7
#include "port/types.h"
struct Player;
struct State;
typedef void (State::*Method)();
extern "C" {
extern char lbl_8036AF20[], lbl_8036B048[], lbl_8036B030[];   // vtables
int fn_80119EA8(char*);
void fn_8011501C(Player*, void (*)(), const char*, State*, int);   // subscribe owner to a named event
void fn_80182A84();
void fn_80182AA8();
}
// functors bound to a member function of the state; the two classes differ only in their vtable
struct Functor { GP(char) vt; GP(State) owner; Method fn; };
struct FunctorA : Functor { void Init(State* o, Method f) { vt = lbl_8036B048; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Method f) { vt = lbl_8036B030; owner = o; fn = f; } };
struct State {
    GP(Player) pl;
    GP(char) vt;
    char pad8[0x4c];
    char m54[0xe8];
    FunctorA onA;
    FunctorB onB, onC, onD;
    S32 m17c;
    void A() asm("fn_8012590C");
    void B() asm("fn_80125B1C");
    void C() asm("fn_80125BB4");
    void D() asm("fn_80125BB8");
};
// Constructor: owner a, vptr, member at +0x54, four state callbacks (vptr, owner, member-function pointer), id b, and two
// event subscriptions on the owner.
extern "C" State* fn_8012447C(State* p, Player* a, int b)
{
    p->pl = a;
    p->vt = lbl_8036AF20;
    fn_80119EA8(p->m54);
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->onC.Init(p, &State::C);
    p->onD.Init(p, &State::D);
    p->m17c = b;
    fn_8011501C(p->pl, fn_80182A84, "LedgeGravity", p, 0);
    fn_8011501C(p->pl, fn_80182AA8, "SetLedgeCriteriaGround", p, 0);
    return p;
}
