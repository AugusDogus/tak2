#include "port/types.h"
#include "game/vtab.h"
struct P { char pad[0x40]; S32 i40; };
struct R { S32 w0, w1, w2, w3, w4, w5; GP(P) p18; F32 f1c; };
struct N { VS7(a) virtual int Q(int, R*, int); };
struct NN : N { char pad[0x3b4 - 4]; GP(NN) next; };
struct A { char pad[4]; GP(NN) head; };
extern "C" {
extern const F32 lbl_80389BB4[];
void Profiler_Start(int);
void Profiler_Stop(int);
}
extern "C" int fn_802DD79C(A* a, int b, R* r) {
    R buf;
    Profiler_Start(0xf);
    r->p18 = 0;
    r->f1c = lbl_80389BB4[0];
    for (NN* n = a->head; n; n = n->next) {
        R* pb = &buf;
        if (n->Q(b, pb, 0)) {
            if (buf.f1c < r->f1c) *r = *pb;
        }
    }
    Profiler_Stop(0xf);
    P* p = r->p18;
    if (p) return p->i40;
    return -1;
}
