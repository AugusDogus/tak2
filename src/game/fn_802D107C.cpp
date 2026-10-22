#include "port/types.h"
#include "game/vtab.h"
struct W {
    char pad[0x198];
    VS8(a) VS8(b) VS3(c)
    virtual void S19(float, float);
    VS7(d)
    virtual void S27(float, float);
    VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o1) VS8(p)
    virtual void S124(float);
    VS1(w)
    virtual void S126(float);
    VS1(x)
    virtual void S128(float, float);
};
struct O {
    char pad[0x2c];
    F32 f2c, f30;
};
extern "C" {
extern F32 lbl_80385314[];
extern const F32 lbl_80385318[];
extern F32 lbl_8038531C[];
void fn_802CE0D4(O*);
float fn_802DBEA0(char*);
float fn_802DBF10(char*);
float fn_802D8A90(char*);
}
extern "C" void fn_802D107C(O* o) {
    char* s = (char*)o + 0x1a0;
    fn_802CE0D4(o);
    W* w = (W*)((char*)o + 0x5c80);
    float a = fn_802DBEA0(s);
    float b = fn_802DBF10(s);
    float c = fn_802D8A90((char*)o + 0x2d14);
    float x = o->f30 - (b + b) - c * lbl_80385314[0];
    float y = o->f2c - (a + a);
    for (int i = 8; i; i--) {
        w->S27(lbl_80385318[0], lbl_80385318[0]);
        w->S19(y * lbl_80385318[0] + a, x * lbl_80385318[0] + c);
        w->S128(lbl_8038531C[0], x);
        w->S126(y);
        w->S124(lbl_80385318[0]);
        w = (W*)((char*)w + 0x1ec);
    }
}
