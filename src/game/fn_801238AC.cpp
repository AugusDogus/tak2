#include "port/types.h"
extern "C" {
extern char lbl_8036BF68[];                   // vtable of this component
extern char lbl_8036C088[], lbl_8036C070[];   // vtables of the two state handler classes
extern char lbl_8036C058[];                   // vtable of the animation event handlers
}
struct Player;
struct State;
typedef void (State::*Handler)();
// functors bound to a member function of the state; the classes differ only in their vtable
struct Functor {
    GP(char) vt;
    GP(State) owner;
    Handler fn;
};
struct FunctorA : Functor { void Init(State* o, Handler f) { vt = lbl_8036C088; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Handler f) { vt = lbl_8036C070; owner = o; fn = f; } };
extern "C" int AvatarRegisterScriptMethod(void*, void*, const char*, int);   // register a named member handler on the player
struct EventFunctor : Functor {
    void Clear() { vt = lbl_8036C058; owner = 0; fn = 0; }
    EventFunctor* Set(State* o, Handler f) { owner = o; fn = f; return this; }
};
struct State {
    GP(Player) pl;
    GP(char) vt;
    char p8[0xec];
    FunctorA onA;
    FunctorB onB, onC, onD, onE, onF, onG, onH;
    EventFunctor stroke, midDive, dive;
    void A() asm("fn_80123E18");
    void B() asm("fn_80182964");
    void C() asm("fn_80182970");
    void D() asm("fn_80123E8C");
    void E() asm("fn_80123EF0");
    void F() asm("fn_80124038");
    void G() asm("fn_80124098");
    void H() asm("fn_8012425C");
    void I() asm("CompleteStroke");
    void J() asm("MidDive");
    void K() asm("CompleteDive");
};
extern "C" State* fn_80150AD4(State*, char*, U32);   // base component constructor
// Component constructor: base, vtable, eight state handlers bound to this and three animation event handlers,
// which are registered on the player by name.
extern "C" State* fn_801238AC(State* p, char* owner, U32 arg)
{
    fn_80150AD4(p, owner, arg);
    p->vt = lbl_8036BF68;
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->onC.Init(p, &State::C);
    p->onD.Init(p, &State::D);
    p->onE.Init(p, &State::E);
    p->onF.Init(p, &State::F);
    p->onG.Init(p, &State::G);
    p->onH.Init(p, &State::H);
    p->stroke.Clear();
    p->midDive.Clear();
    p->dive.Clear();
    AvatarRegisterScriptMethod(p->pl, p->stroke.Set(p, &State::I), "CompleteStroke", 0);
    AvatarRegisterScriptMethod(p->pl, p->midDive.Set(p, &State::J), "MidDive", 0);
    AvatarRegisterScriptMethod(p->pl, p->dive.Set(p, &State::K), "CompleteDive", 0);
    return p;
}
