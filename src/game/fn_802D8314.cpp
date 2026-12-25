#include "port/types.h"
#include "game/vtab.h"
struct WB {
    char pad[0x198];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS5(m)
    virtual void S100(int, float, float);
    virtual void S101(int);
    VS8(n) VS7(o1)
    virtual void S118(float);
    virtual float S119();
    virtual void S120(float);
};
struct W : WB {
    S32 i19c;
    char sub1a0[0x1b0 - 0x1a0];
    F32 f1b0;
};
extern "C" {
void Sphere__CopyProperties(W*, W*);
int fn_802D68E0(char*);
}
extern "C" void fn_802D8314(W* a, W* b) {
    Sphere__CopyProperties(a, b);
    a->S100(b->i19c, 0.0f, 0.0f);
    a->S101(fn_802D68E0(b->sub1a0));
    a->S118(b->S119());
    a->S120(b->f1b0);
}
