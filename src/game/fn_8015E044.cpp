#include "port/types.h"
struct Ride;
typedef void (Ride::*Handler)();
extern "C" {
extern char lbl_8036CBD8[];              // vtable of the component
extern char lbl_8036CCE8[], lbl_8036CCD0[];     // vtables of the two event handler kinds
}
// functors bound to a member function of the component; the two classes differ only in their vtable
struct Functor { GP(char) vt; GP(Ride) owner; Handler fn; };
struct FunctorA : Functor { void Init(Ride* o, Handler f) { vt = lbl_8036CCE8; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(Ride* o, Handler f) { vt = lbl_8036CCD0; owner = o; fn = f; } };
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned int, void* p) { return p; }
#endif
struct Cell { S32 w[8]; };
// growable array: `n` elements allocated at once
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    Array(int n, int clear = 0) {
        data = PORT_NEW_ARR(T, n);
        count = 0;
        cap = n;
        grow = n;
        clearOnFree = clear;
        f14 = 0;
    }
};
struct Ride {
    GP(char) owner;
    GP(char) vt;
    char state[0x108];
    char box[0x10];                      // +0x110
    FunctorA onA;                        // +0x120
    FunctorB onB, onC, onD;
    char p160[0x10];
    char cells[0x18];                    // +0x170
    void A() asm("fn_8015FEA0");
    void B() asm("fn_8015E1B0");
    void C() asm("fn_8015E2A8");
    void D() asm("fn_8015E29C");
};
extern "C" int fn_8013DBD8(Ride*, char*, U32);     // base component constructor
extern "C" char* fn_80154C30(char* p, char* a, char* b);
extern "C" Ride* fn_8015E044(Ride* s, char* owner, U32 arg)
{
    fn_8013DBD8(s, owner, arg);
    s->vt = lbl_8036CBD8;
    fn_80154C30(s->box, owner, s->state);
    s->onA.Init(s, &Ride::A);
    s->onB.Init(s, &Ride::B);
    s->onC.Init(s, &Ride::C);
    s->onD.Init(s, &Ride::D);
    new (s->cells) Array<Cell>(8);
    return s;
}
