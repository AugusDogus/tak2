// ppcdiff-run: --sane
#include "port/types.h"
struct Trail;
typedef void (Trail::*Handler)();
extern "C" {
extern char lbl_8036CE28[];              // vtable of the component
extern char lbl_8036CF38[], lbl_8036CF20[];     // vtables of the two event handler kinds
}
// functors bound to a member function of the component; the two classes differ only in their vtable
struct Functor { GP(char) vt; GP(Trail) owner; Handler fn; };
struct FunctorA : Functor { void Init(Trail* o, Handler f) { vt = lbl_8036CF38; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(Trail* o, Handler f) { vt = lbl_8036CF20; owner = o; fn = f; } };
struct Point { F32 x, y, z; Point() {} };
struct Path { Point p[6]; };
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned int, void* p) { return p; }
#endif
struct Trail {
    GP(char) owner;
    GP(char) vt;
    char state[0x108];
    char box[0x10];
    FunctorA onA;
    FunctorB onB, onC, onD, onE, onF, onG;
    char p190[0x30];
    char path[0x48];                     // +0x1c0 (inferred: ends at the scalar +0x208)
    void A() asm("fn_80159954");
    void B() asm("fn_801591CC");
    void C() asm("fn_8015A27C");
    void D() asm("fn_80159254");
    void E() asm("fn_801592C8");
    void F() asm("fn_8015935C");
    void G() asm("fn_801593E8");
};
extern "C" int fn_8013DBD8(Trail*, char*, U32);     // base component constructor
extern "C" char* fn_80154C30(char* p, char* a, char* b);   // link record constructor
// Constructor of a player component (s) derived from the fn_8013DBD8 base: a link record at +0x110 (owner and the
// component's hook s+8), seven event handlers (s+0x120..s+0x180) and an array of six empty members. Returns s.
extern "C" Trail* fn_80158F8C(Trail* s, char* owner, U32 arg)
{
    fn_8013DBD8(s, owner, arg);
    s->vt = lbl_8036CE28;
    fn_80154C30(s->box, owner, s->state);
    s->onA.Init(s, &Trail::A);
    s->onB.Init(s, &Trail::B);
    s->onC.Init(s, &Trail::C);
    s->onD.Init(s, &Trail::D);
    s->onE.Init(s, &Trail::E);
    s->onF.Init(s, &Trail::F);
    s->onG.Init(s, &Trail::G);
    new (s->path) Path;
    return s;
}
