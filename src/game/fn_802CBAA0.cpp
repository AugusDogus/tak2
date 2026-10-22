#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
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
extern F32 lbl_803850F8[];
extern F32 lbl_803850FC[];
extern char lbl_803850E8[];
double fn_8018F6F8(const char*);   // atof: a string (was declared int: a truncated pointer on the host; 2026-10-07)
char* fn_802D6284(char*, ...);
void fn_802CA110(O*);
void fn_802C9F10(O*);
}
extern "C" void fn_802CBAA0(O* o) {
    X* x = o->S54();
    if (!x || o->i0c0 == 0) {
        fn_802CA110(o);
        return;
    }
    float step = x->f460;
    if (step == lbl_803850F8[0]) step = (x->f45c - x->f458) * lbl_803850FC[0];
    float t = (float)fn_8018F6F8(x->S39(1)) + step;
    if (!(t <= x->f45c)) t = x->f45c;
    char* s = fn_802D6284(lbl_803850E8, (double)t);
    x->S82(1, s);
    fn_802C9F10(o);
}
