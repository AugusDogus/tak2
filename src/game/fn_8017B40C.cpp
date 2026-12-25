// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x14
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x15
#include "port/types.h"
struct Level { S32 m0; S32 type; };
struct Game { char pad0[0x3a0]; GP(Level) level; };
extern "C" {
extern GP(Game) lbl_80404F64;
extern char lbl_8036C370[];               // vtable of this component
extern char lbl_8036C478[], lbl_8036C460[];   // vtables of the two event handler classes
extern const F32 lbl_80406F74;            // pi/4
}
struct State;
typedef void (State::*Handler)();
// functors bound to a member function of the state; the two classes differ only in their vtable
struct Functor {
    GP(char) vt;
    GP(State) owner;
    Handler fn;
};
struct FunctorA : Functor { void Init(State* o, Handler f) { vt = lbl_8036C478; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(State* o, Handler f) { vt = lbl_8036C460; owner = o; fn = f; } };
struct State {
    S32 avatar;
    GP(char) vt;
    char p8[0xec];
    FunctorA onA;                         // +0xf4
    FunctorB onB, onC, onD;
    char p134[0x174 - 0x134];
    F32 m174, m178, m17c, m180, m184, m188, m18c;
    char p190[0x1b4 - 0x190];
    F32 m1b4, m1b8;
    S32 flag;                             // +0x1bc
    void A() asm("fn_8017BCDC");
    void B() asm("fn_8017B55C");
    void C() asm("fn_8017B568");
    void D() asm("fn_8017B558");
};
extern "C" State* fn_80152D40(State*, int, char*);   // base component constructor
// Constructor: base (id a, owner b), vptr, four state callbacks (vptr, owner, member-function pointer), tuning
// floats, and a flag for level type 0x14.
extern "C" State* fn_8017B40C(State* p, int a, char* b)
{
    fn_80152D40(p, a, b);
    p->vt = lbl_8036C370;
    p->onA.Init(p, &State::A);
    p->onB.Init(p, &State::B);
    p->onC.Init(p, &State::C);
    p->onD.Init(p, &State::D);
    p->m174 = 5.0f;
    p->m178 = -6.0f;
    p->m17c = lbl_80406F74;
    p->m180 = lbl_80406F74 * 0.5f;
    p->m184 = 0.25f;
    p->m188 = lbl_80406F74;
    p->m18c = 5.0f;
    p->m1b4 = lbl_80406F74;
    p->m1b8 = 0.0f;
    p->flag = lbl_80404F64->level->type == 0x14;
    return p;
}
