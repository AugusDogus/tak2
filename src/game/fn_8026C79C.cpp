#include "port/types.h"
extern "C" { void* Heap_New(unsigned n); void* TrackPath__Construct(void* m, void* x, char* name, int n, int a); void* fn_8026E740(void* m, void* x, char* name, int n, int a); void* fn_8026F3D0(void* m, void* x, char* name, int n, int a); }
struct Nd { GP(void) p0; GP(Nd) p4; };
struct O { char pad[8]; U32 c8; GP(Nd) cc; };
struct X { char pad[0x40]; S32 c40; char pad2[4]; char b48[1]; };
extern "C" void PathGroup__AddPath(O* o, X* x, int a) {
    void* p = 0;
    switch (o->c8) {
    case 0: p = TrackPath__Construct(Heap_New(0x84), x, x->b48, x->c40, a); break;
    case 1: p = fn_8026E740(Heap_New(0x78), x, x->b48, x->c40, 0); break;
    case 2: p = fn_8026F3D0(Heap_New(0x80), x, x->b48, x->c40, 0); break;
    default: break;
    }
    Nd* n = (Nd*)Heap_New(8);
    Nd* old = o->cc;
    o->cc = n;
    n->p4 = old;
    n->p0 = p;

}
