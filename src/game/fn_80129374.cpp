// ppcdiff-run: --sane
#include "port/types.h"
extern "C" {
extern char lbl_8036D3D0[];              // vtable of the component
extern char lbl_8036D4C8[];              // vtable of its event handlers
void fn_80115048(void*, void*, const char*, int);           // in a2=4   register a named member handler on the player
}
struct Player;
struct State;
typedef void (State::*Handler)();
struct Functor { GP(char) vt; GP(State) owner; Handler fn; };
struct EventFunctor : Functor {
    void Clear() { vt = lbl_8036D4C8; owner = 0; fn = 0; }
    EventFunctor* Set(State* o, Handler f) { owner = o; fn = f; return this; }
};
struct State {
    GP(Player) pl;
    GP(char) vt;
    char p8[0x108];
    EventFunctor a, b, c, d;
    void A() asm("fn_80129A18");
    void B() asm("fn_80129A40");
    void C() asm("fn_80129B18");
    void D() asm("fn_80129B1C");
};
extern "C" State* fn_8013DBD8(State*, char*, U32);     // base component constructor
// Constructor of a player component derived from the fn_8013DBD8 base with four event handlers
// (+0x110..+0x140) registered on the player under their names.
extern "C" State* fn_80129374(State* p, char* owner, U32 arg)
{
    fn_8013DBD8(p, owner, arg);
    p->vt = lbl_8036D3D0;
    p->a.Clear();
    p->b.Clear();
    p->c.Clear();
    p->d.Clear();
    fn_80115048(p->pl, p->a.Set(p, &State::A), "WallSplatFreeze", 0);
    fn_80115048(p->pl, p->b.Set(p, &State::B), "WallSplatRepel", 0);
    fn_80115048(p->pl, p->c.Set(p, &State::C), "BeginProneGetup", 0);
    fn_80115048(p->pl, p->d.Set(p, &State::D), "EndProneGetup", 0);
    return p;
}
