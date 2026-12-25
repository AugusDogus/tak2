#include "port/types.h"
extern "C" char lbl_8036D4E0[];       // vtable of this state
extern "C" char lbl_8036D5F8[];       // vtable of its functor
extern "C" char lbl_8036D610[];       // vtable of the lazy value base
extern "C" char lbl_8036D5D8[];       // vtable of its lazy value
struct State;
typedef void (State::*Method)();
struct Functor {
    GP(char) vt; GP(State) owner; Method fn;
    void Init(State* o, Method f) { vt = lbl_8036D5F8; owner = o; fn = f; }
};
// a value computed on demand by a member function of the owner
struct LazyBase {
    S32 valid; GP(char) vt;
    void InitBase() { vt = lbl_8036D610; valid = 0; }
};
struct Lazy : LazyBase {
    GP(State) owner; Method fn; F32 value[6];
    void Init() { InitBase(); vt = lbl_8036D5D8; owner = 0; fn = 0; }
};
struct State {
    S32 avatar; GP(char) vt; char p8[0x108];
    Functor onA; Lazy lazy; char x14c[0xc];
    void A() asm("fn_801095B4");
};
extern "C" State* fn_8013DBD8(State*, int, int);
extern "C" int fn_80154C30(char*, int, char*);
extern "C" State* fn_8010936C(State* p, int a, int c)
{
    fn_8013DBD8(p, a, c);
    p->vt = lbl_8036D4E0;
    p->onA.Init(p, &State::A);
    p->lazy.Init();
    fn_80154C30(p->x14c, a, p->p8);
    return p;
}
