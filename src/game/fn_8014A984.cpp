#include "port/types.h"
extern "C" {
extern char lbl_8036C0A0[];                   // vtable of the component
extern char lbl_8036C1C0[], lbl_8036C1A8[];   // vtables of the two state handler classes
extern char lbl_8036C190[];                   // vtable of the animation event handlers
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
struct FunctorA : Functor { void Init(State* o, Handler f) { vt = lbl_8036C1C0; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Handler f) { vt = lbl_8036C1A8; owner = o; fn = f; } };
extern "C"  int  AvatarRegisterScriptMethod(void*, void*, const char*, int);   // register a named member handler on the player
struct EventFunctor : Functor {
    void Clear() { vt = lbl_8036C190; owner = 0; fn = 0; }
    EventFunctor* Set(State* o, Handler f) { owner = o; fn = f; return this; }
};
struct State {
    GP(Player) pl;
    GP(char) vt;
    char hook[0xec];                     // +0x8
    char link[0x18];                     // +0xf4
    FunctorA onA;                        // +0x10c
    FunctorB onB, onC, onD, onE, onF;
    EventFunctor stroke, jump;           // +0x16c, +0x17c
    GP(char) data;                       // +0x18c -> tuning
    char tuning[0xc8];
    void A() asm("fn_8014B714");
    void B() asm("fn_8014BB00");
    void C() asm("fn_8014BC38");
    void D() asm("fn_8014BC48");
    void E() asm("fn_8014BCE8");
    void F() asm("fn_8014BCEC");
    void G() asm("CompleteSurfaceStroke");
    void H() asm("CompleteJump");
};
extern "C" State* fn_80150AD4(State*, char*, U32);   // base component constructor
extern "C"  char*  fn_80154C30(char* p, char* a, char* b);
// Constructor of a player component (s) derived from the fn_80150AD4 base: a link record at +0xf4 (owner and the
// component's hook s+8), six state handlers, two animation event handlers registered on the player under their
// names, and the data pointer +0x18c (-> s+0x190). Returns s.
extern "C" State* fn_8014A984(State* s, char* owner, U32 arg)
{
    fn_80150AD4(s, owner, arg);
    s->vt = lbl_8036C0A0;
    fn_80154C30(s->link, owner, s->hook);
    s->onA.Init(s, &State::A);
    s->onB.Init(s, &State::B);
    s->onC.Init(s, &State::C);
    s->onD.Init(s, &State::D);
    s->onE.Init(s, &State::E);
    s->onF.Init(s, &State::F);
    s->stroke.Clear();
    s->jump.Clear();
    s->data = s->tuning;
    AvatarRegisterScriptMethod(s->pl, s->stroke.Set(s, &State::G), "CompleteSurfaceStroke", 0);
    AvatarRegisterScriptMethod(s->pl, s->jump.Set(s, &State::H), "CompleteJump", 0);
    return s;
}
