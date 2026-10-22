#include "port/types.h"
#include "game/vtab.h"
struct W {
    char pad[4];
    GP(W) child;
    GP(W) sib;
    char pad2[0x198 - 0xc];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h)
    VS6(i)
    virtual void Upd();
    virtual void Bounds(F32* a, F32* b, F32* c, F32* d);
};
extern "C" void fn_802D4A84(W* w, F32* a, F32* b, F32* c, F32* d) {
    w->Upd();
    for (W* n = w->child; n; n = n->sib) {
        float x0;
        float y0;
        float x1;
        float y1;
        n->Bounds(&x0, &y0, &x1, &y1);
        if (*a > x0) *a = x0;
        if (*b > y0) *b = y0;
        if (*c < x1) *c = x1;
        if (*d < y1) *d = y1;
    }
}
