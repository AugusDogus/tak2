// ppcdiff-run: --sane
#include "port/types.h"
struct Ride;
typedef void (Ride::*Handler)();
extern "C" {
extern char lbl_8036C968[];              // vtable of the component
extern char lbl_8036CA98[], lbl_8036CA80[];     // vtables of the two event handler kinds
extern char lbl_8036D610[], lbl_8036CA60[];     // vtables of the signal slot (base, final)
}
// functors bound to a member function of the component; the two classes differ only in their vtable
struct Functor { GP(char) vt; GP(Ride) owner; Handler fn; };
struct FunctorA : Functor { void Init(Ride* o, Handler f) { vt = lbl_8036CA98; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(Ride* o, Handler f) { vt = lbl_8036CA80; owner = o; fn = f; } };
// signal connection: base part (link, vtable) and an empty target
struct SlotBase {
    S32 link;
    GP(char) vt;
    SlotBase() { vt = lbl_8036D610; link = 0; }
};
struct Slot : SlotBase {
    GP(Ride) owner;
    Handler fn;
    Slot() { vt = lbl_8036CA60; owner = 0; fn = 0; }
};
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned int, void* p) { return p; }
#endif
struct Ride {
    GP(char) owner;
    GP(char) vt;
    char state[0x108];
    FunctorA onA;                        // +0x110
    FunctorB onB, onC, onD, onE, onF, onG;
    char slot[0x14];                     // +0x180
    void A() asm("fn_8015DCBC");
    void B() asm("fn_8015CA54");
    void C() asm("fn_8015CBF4");
    void D() asm("fn_8015CD04");
    void E() asm("fn_8015CD8C");
    void F() asm("fn_8015CD14");
    void G() asm("fn_8015CD58");
};
extern "C" int fn_8013DBD8(Ride*, char*, U32);     // base component constructor
// Constructor of a player component (s) derived from the fn_8013DBD8 base: seven event handlers (s+0x110..s+0x170,
// each a vptr, the component and a member-function pointer) and an empty signal slot at +0x180. Returns s.
extern "C" Ride* fn_8015C798(Ride* s, char* owner, U32 arg)
{
    fn_8013DBD8(s, owner, arg);
    s->vt = lbl_8036C968;
    s->onA.Init(s, &Ride::A);
    s->onB.Init(s, &Ride::B);
    s->onC.Init(s, &Ride::C);
    s->onD.Init(s, &Ride::D);
    s->onE.Init(s, &Ride::E);
    s->onF.Init(s, &Ride::F);
    s->onG.Init(s, &Ride::G);
    new (s->slot) Slot;
    return s;
}
