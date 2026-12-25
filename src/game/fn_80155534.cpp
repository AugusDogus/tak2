#include "port/types.h"
extern "C" char lbl_8036BA40[];
extern "C" char lbl_8036D610[];
extern "C" char lbl_8036BB48[];
extern "C" char lbl_8036BB30[];
struct State;
typedef void (State::*Method)();
// functor bound to a member function of the state
struct Functor {
    GP(char) vt;
    GP(State) owner;
    Method fn;
    void Init(State* o, Method f) { vt = lbl_8036BB30; owner = o; fn = f; }
};
// signal connection: base part (link, vtable) and an empty target
struct SlotBase {
    S32 link;
    GP(char) vt;
    SlotBase() { vt = lbl_8036D610; link = 0; }
};
struct Slot : SlotBase {
    GP(State) owner;
    Method fn;
    Slot() { vt = lbl_8036BB48; owner = 0; fn = 0; }
};
inline void* operator new(unsigned, void* p) { return p; }
struct State {
    S32 avatar;
    GP(char) vt;
    char p8[0xf0];
    char slot[0x14];
    S32 f10c, f110;
    Functor onA;
    void A() asm("fn_80155DCC");
};
extern "C" char* fn_8012A4C8(State*, int, int);
extern "C" State* fn_80155534(State* p, int a, int b)
{
    fn_8012A4C8(p, a, b);
    p->vt = lbl_8036BA40;
    new (p->slot) Slot;
    p->onA.Init(p, &State::A);
    return p;
}
