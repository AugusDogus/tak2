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
    for (int i = 0; i < 18; i++) {
        if (o->w0[i] && o->w1[i] && o->w2[i] && o->w3[i]) {
            o->w0[i]->S51();
            o->w1[i]->S51();
            o->w2[i]->S51();
            o->w3[i]->S51();
            if (o->y[i]) o->y[i]->S23(0);
        }
    }
    o->i444 = 1;
}
