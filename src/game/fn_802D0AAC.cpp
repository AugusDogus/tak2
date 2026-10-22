#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct El { char pad[0x198]; VS5(a) virtual void S5(); };
struct Obj {
    char pad[0x198];
    VS8(a) VS7(b) virtual void S15(float, float);
    VS5(c) virtual void S21(float, float);
    VS5(d) virtual void S27(float, float);
    VS3(e) virtual void S31(float, float, float, float);
    VS8(f1) VS8(f2) VS8(f3) VS8(f4) VS8(f5) VS8(f6) VS8(f7) VS8(f8) VS8(f9) VS2(g)
    virtual void S106(float, float, float, float);
    virtual void S107(float, float, float);
    virtual void S108(int, int, int, int);
    VS2(h)
    virtual void S111(int, float, float, float, float);
    virtual void S112(int, float, float);
    virtual void S113(int, int, int, int, int);
    VS3(i)
    virtual void S117(int, float, float);
    virtual void S118(int, float, float);
};
extern "C" {
extern const float lbl_803852E8[], lbl_803852EC[], lbl_803852F0[], lbl_803852F4[], lbl_803852F8[], lbl_803852FC[];
extern const float lbl_80385300[], lbl_80385304[], lbl_80385308[], lbl_8038530C[];
void fn_802CD75C(void*);
void fn_802D32EC(void*, float, float, float, float);
}
extern "C" void fn_802D0AAC(Obj* o)
{
    fn_802CD75C(o);
    for (int i = 0; i < 8; i++)
        ((El*)((char*)o + 0x5c80 + i * 0x1ec))->S5();
    o->S15(lbl_803852E8[0], lbl_803852EC[0]);
    o->S27(lbl_803852F0[0], lbl_803852F0[0]);
    o->S21(lbl_803852F0[0], lbl_803852F0[0]);
    o->S31(lbl_803852F4[0], lbl_803852F4[0], lbl_803852F8[0], lbl_803852FC[0]);
    fn_802D32EC((char*)o + 0x2f10, lbl_80385300[0], lbl_80385300[0], lbl_80385304[0], lbl_80385300[0]);
    o->S106(lbl_80385300[0], lbl_80385300[0], lbl_80385304[0], lbl_80385300[0]);
    o->S107(lbl_80385308[0], lbl_803852F4[0], lbl_803852F0[0]);
    o->S108(1, 0xff, 2, 2);
    for (int i = 0; i <= 7; i++) {
        o->S111(i, lbl_80385300[0], lbl_80385300[0], lbl_80385304[0], lbl_80385300[0]);
        o->S112(i, lbl_8038530C[0], lbl_803852F4[0]);
        o->S113(i, 0, 0xff, 2, 2);
    }
    for (int i = 0; i <= 3; i++) {
        o->S117(i, lbl_803852F4[0], lbl_803852F4[0]);
        o->S118(i, lbl_803852F0[0], lbl_80385300[0]);
    }
}
