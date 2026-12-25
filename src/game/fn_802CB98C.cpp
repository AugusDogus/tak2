#include "port/types.h"
#include "game/vtab.h"
struct XB {
    char pad[0x10];
    VS8(a) VS8(b) VS8(c) VS8(d) VS6(e)
    virtual char* S39(int);   // returns a text value
    VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS3(q)
    virtual void S82(int, char*);
};
struct X : XB { char pad2[0x458 - 0x14]; F32 f458, f45c, f460; };
struct OB {
    char pad[0x10];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS6(g)
    virtual X* S54();
};
struct O : OB { char pad2[0xc0 - 0x14]; S32 i0c0; };
extern "C" {
double atof(const char*);   // atof: a string (was declared int: a truncated pointer on the host; 2026-10-07)
char* CMenuItem_Printf(char*, ...);
void BaseMenu__FocusParent(O*);
void BaseMenu__Activate(O*);
}
extern "C" void fn_802CB98C(O* o) {
    X* x = o->S54();
    if (!x || o->i0c0 == 0) {
        BaseMenu__FocusParent(o);
        return;
    }
    float step = x->f460;
    if (step == 0.0f) step = (x->f45c - x->f458) * 0.05f;
    float t = (float)atof(x->S39(1)) - step;
    if (!(t >= x->f458)) t = x->f458;
    x->S82(1, CMenuItem_Printf("%.4f", t));
    BaseMenu__Activate(o);
}
