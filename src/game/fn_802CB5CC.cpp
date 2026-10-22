#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS3(g) virtual void S51(); };
struct Y { char pad[0x2c]; VS8(a) VS8(b) VS8(c) virtual void S23(int); };
struct O {
    char pad[0x260];
    GP(W) w0[18];
    GP(W) w1[18];
    GP(W) w2[18];
    GP(W) w3[18];
    char padx[0x30];
    GP(Y) y[18];
    char pad2[0x444 - 0x3f8];
    S32 i444;
};
extern "C" void fn_802CB5CC(O* o) {
    GP(W)* p = o->w0;
    int off = 0;
    for (int n = 0x12; n; n--) {
        W* x = *p++;
        if (x && *(GP(W)*)((char*)o + 0x2a8 + off) && *(GP(W)*)((char*)o + 0x2f0 + off) && *(GP(W)*)((char*)o + 0x338 + off)) {
            x->S51();
            (*(GP(W)*)((char*)o + 0x2a8 + off))->S51();
            (*(GP(W)*)((char*)o + 0x2f0 + off))->S51();
            (*(GP(W)*)((char*)o + 0x338 + off))->S51();
            Y* y = *(GP(Y)*)((char*)o + 0x3b0 + off);
            if (y) y->S23(0);
        }
        off += 4;
    }
    o->i444 = 1;
}
