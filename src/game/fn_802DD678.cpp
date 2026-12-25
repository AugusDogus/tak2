#include "port/types.h"
#include "game/vtab.h"
struct R { S32 w0, w1, w2, w3, w4, w5; S32 p18; F32 f1c; };
struct N { VS7(a) virtual int Q(int, R*, int); };
struct NN : N { char pad[0x3b4 - 4]; GP(NN) next; };
struct A { char pad[4]; GP(NN) head; };
extern "C" {
extern const F32 lbl_80389BB0[];
void Profiler_Start(int);
void Profiler_Stop(int);
}
extern "C" int fn_802DD678(A* a, int b, R* r, int c) {
    R buf;
    Profiler_Start(0xf);
    r->p18 = 0;
    r->f1c = lbl_80389BB0[0];
    for (NN* n = a->head; n; n = n->next) {
        R* pb = &buf;
        if (n->Q(b, pb, c)) {
            if (buf.f1c < r->f1c) *r = *pb;
        }
    }
    Profiler_Stop(0xf);
    int res = 1;
    if (!r->p18) res = 0;
    return res;
}
