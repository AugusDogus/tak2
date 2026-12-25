// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
extern "C" char lbl_8036E278[];               // vtable of this component
extern "C" char lbl_8036E380[], lbl_8036E368[];   // vtables of the two event handler kinds
struct State;
typedef void (State::*Method)();
struct Timers { char d[0xe8]; Timers* Init() asm("fn_80119EA8"); };
// functors bound to a member function of the state; the two classes differ only in their vtable
struct Functor { GP(char) vt; GP(State) owner; Method fn; };
struct FunctorA : Functor { void Init(State* o, Method f) { vt = lbl_8036E380; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Method f) { vt = lbl_8036E368; owner = o; fn = f; } };
struct State {
    S32 avatar; GP(char) vt; S32 f8; S32 id; Timers timers;
    FunctorA on0, on1, on2, on3; FunctorB on4; FunctorA on5, on6; S32 p168[2]; S32 x170;
    void M0() asm("fn_80145D90");
    void M1() asm("fn_80145D9C");
    void M2() asm("fn_801825BC");
    void M3() asm("fn_80145DC4");
    void M4() asm("fn_80146380");
    void M5() asm("fn_80145DFC");
    void M6() asm("fn_80145E00");
};
// Constructor of a component (owner at +0, id at +0xc): sets its vtable, constructs the state block at +0x10 and
// binds the seven event handlers at +0xf8..+0x158 (16 bytes each: vtable, self, method) to this; +0x170 cleared.
extern "C" State* fn_801458FC(State* p, S32 owner, S32 id)
{
    p->avatar = owner;
    p->vt = lbl_8036E278;
    p->id = id;
    p->timers.Init();
    p->on0.Init(p, &State::M0);
    p->on1.Init(p, &State::M1);
    p->on2.Init(p, &State::M2);
    p->on3.Init(p, &State::M3);
    p->on4.Init(p, &State::M4);
    p->on5.Init(p, &State::M5);
    p->on6.Init(p, &State::M6);
    p->x170 = 0;
    return p;
}
